#define _POSIX_C_SOURCE 200809L
#include "monitor.h"
#include <arpa/inet.h>
#include <errno.h>
#include <getopt.h>
#include <poll.h>
#include <pthread.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>

struct shared_state {
    pthread_mutex_t mutex;
    pthread_cond_t condition;
    int stop, valid;
    struct health_sample sample;
    int interval;
    size_t max_log;
    const char *log_path;
};

static volatile sig_atomic_t stopped;
static void stop_handler(int signo) { (void)signo; stopped = 1; }

static int wait_interval(struct shared_state *s, int seconds)
{
    struct timespec until;
    if (clock_gettime(CLOCK_MONOTONIC, &until) != 0) return 1;
    until.tv_sec += seconds;
    pthread_mutex_lock(&s->mutex);
    while (!s->stop) {
        int rc = pthread_cond_timedwait(&s->condition, &s->mutex, &until);
        if (rc == ETIMEDOUT) break;
        if (rc != 0) { s->stop = 1; break; }
    }
    int stop = s->stop;
    pthread_mutex_unlock(&s->mutex);
    return stop;
}

static void *monitor_thread(void *arg)
{
    struct shared_state *s = arg;
    struct cpu_counters previous;
    int baseline = cpu_read("/proc/stat", &previous) == 0;
    int delay = 1;
    while (!wait_interval(s, delay)) {
        struct health_sample sample;
        if (!baseline) {
            baseline = cpu_read("/proc/stat", &previous) == 0;
            delay = 1;
            continue;
        }
        int rc = sample_collect(&previous, &sample);
        pthread_mutex_lock(&s->mutex);
        s->valid = rc == 0;
        if (s->valid) s->sample = sample;
        pthread_mutex_unlock(&s->mutex);
        if (rc == 0) {
            char line[256];
            if (sample_json(&sample, line, sizeof line) >= 0 &&
                log_append(s->log_path, line, s->max_log) != 0)
                perror("log_append");
        } else {
            fprintf(stderr, "Unable to collect system metrics; retrying\n");
        }
        delay = s->interval;
    }
    return NULL;
}

static int send_all(int fd, const char *p, size_t len)
{
    while (len) {
        ssize_t n = send(fd, p, len, MSG_NOSIGNAL);
        if (n < 0 && errno == EINTR && !stopped) continue;
        if (n <= 0) return -1;
        p += n; len -= (size_t)n;
    }
    return 0;
}

/* Exactly one bounded, newline-terminated request per TCP connection. */
static void serve_client(int fd, struct shared_state *s)
{
    char req[32], response[256];
    size_t used = 0;
    int complete = 0;
    struct timeval timeout = {.tv_sec = 2, .tv_usec = 0};
    (void)setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof timeout);
    struct timespec start, now;
    if (clock_gettime(CLOCK_MONOTONIC, &start) != 0) return;
    while (!complete && used < sizeof req - 1 && !stopped) {
        if (clock_gettime(CLOCK_MONOTONIC, &now) != 0) return;
        long elapsed = (now.tv_sec - start.tv_sec) * 1000L +
                       (now.tv_nsec - start.tv_nsec) / 1000000L;
        if (elapsed >= 2000) return;
        struct pollfd pfd = { .fd = fd, .events = POLLIN };
        int r = poll(&pfd, 1, (int)(2000 - elapsed));
        if (r < 0 && errno == EINTR) continue;
        if (r <= 0 || !(pfd.revents & POLLIN)) return;
        ssize_t n = recv(fd, req + used, sizeof req - 1 - used, MSG_DONTWAIT);
        if (n < 0 && (errno == EAGAIN || errno == EINTR)) continue;
        if (n <= 0) return;
        used += (size_t)n;
        char *newline = memchr(req, '\n', used);
        if (newline) {
            /* Frame the first line independent of TCP packet boundaries. */
            used = (size_t)(newline - req) + 1;
            complete = 1;
        }
    }
    const char *reply = "ERROR invalid request\n";
    if (complete && ((used == 7 && memcmp(req, "STATUS\n", 7) == 0) ||
                     (used == 8 && memcmp(req, "STATUS\r\n", 8) == 0))) {
        struct health_sample sample;
        pthread_mutex_lock(&s->mutex);
        int valid = s->valid;
        if (valid) sample = s->sample;
        pthread_mutex_unlock(&s->mutex);
        reply = "BUSY no sample yet\n";
        if (valid && sample_json(&sample, response, sizeof response) >= 0)
            reply = response;
    }
    (void)send_all(fd, reply, strlen(reply));
}

static int parse_number(const char *str, long min, long max, long *out)
{
    char *end;
    errno = 0;
    long value = strtol(str, &end, 10);
    if (errno || end == str || *end || value < min || value > max) return -1;
    *out = value;
    return 0;
}

static void usage(const char *name)
{
    fprintf(stderr, "Usage: %s [--bind IPv4] [--port 1..65535] "
        "[--interval 1..3600] [--log PATH] [--max-log 256..10485760]\n", name);
}

int main(int argc, char **argv)
{
    struct shared_state s = {.mutex = PTHREAD_MUTEX_INITIALIZER,
        .interval = 5, .max_log = 65536, .log_path = "health.log"};
    const char *bind_address = "127.0.0.1";
    long port = 9000, number;
    static const struct option options[] = {
        {"bind", required_argument, 0, 'b'}, {"port", required_argument, 0, 'p'},
        {"interval", required_argument, 0, 'i'}, {"log", required_argument, 0, 'l'},
        {"max-log", required_argument, 0, 'm'}, {"help", no_argument, 0, 'h'},
        {0, 0, 0, 0}
    };
    int opt;
    while ((opt = getopt_long(argc, argv, "b:p:i:l:m:h", options, NULL)) != -1) {
        switch (opt) {
        case 'b': bind_address = optarg; break;
        case 'p': if (parse_number(optarg, 1, 65535, &port)) goto invalid; break;
        case 'i': if (parse_number(optarg, 1, 3600, &number)) goto invalid;
                  s.interval = (int)number; break;
        case 'l': s.log_path = optarg; break;
        case 'm': if (parse_number(optarg, 256, 10485760, &number)) goto invalid;
                  s.max_log = (size_t)number; break;
        case 'h': usage(argv[0]); return 0;
        default: goto invalid;
        }
    }
    if (optind != argc) goto invalid;
    struct sockaddr_in addr = {.sin_family = AF_INET, .sin_port = htons((unsigned short)port)};
    if (inet_pton(AF_INET, bind_address, &addr.sin_addr) != 1) goto invalid;
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd < 0) { perror("socket"); return 1; }
    int yes = 1;
    if (setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof yes) != 0 ||
        bind(fd, (struct sockaddr *)&addr, sizeof addr) != 0 ||
        listen(fd, 16) != 0) { perror("listen setup"); close(fd); return 1; }

    pthread_condattr_t attr;
    int rc = pthread_condattr_init(&attr);
    if (rc) { fprintf(stderr, "condition attributes: %s\n", strerror(rc)); close(fd); return 1; }
    rc = pthread_condattr_setclock(&attr, CLOCK_MONOTONIC);
    if (!rc) rc = pthread_cond_init(&s.condition, &attr);
    pthread_condattr_destroy(&attr);
    if (rc) { fprintf(stderr, "condition: %s\n", strerror(rc)); close(fd); return 1; }

    struct sigaction action = {.sa_handler = stop_handler};
    sigemptyset(&action.sa_mask);
    if (sigaction(SIGINT, &action, NULL) != 0 || sigaction(SIGTERM, &action, NULL) != 0) {
        perror("sigaction"); close(fd); return 1;
    }
    sigset_t signals;
    sigemptyset(&signals); sigaddset(&signals, SIGINT); sigaddset(&signals, SIGTERM);
    rc = pthread_sigmask(SIG_BLOCK, &signals, NULL);
    if (rc) { fprintf(stderr, "signal mask: %s\n", strerror(rc)); close(fd); return 1; }
    pthread_t worker;
    rc = pthread_create(&worker, NULL, monitor_thread, &s);
    if (rc) { fprintf(stderr, "thread: %s\n", strerror(rc)); close(fd); return 1; }
    rc = pthread_sigmask(SIG_UNBLOCK, &signals, NULL);
    if (rc) stopped = 1;
    fprintf(stderr, "Health server listening on %s:%ld (sample interval %d s)\n",
            bind_address, port, s.interval);
    int exit_status = 0;
    while (!stopped) {
        struct pollfd p = {.fd = fd, .events = POLLIN};
        int n = poll(&p, 1, 250);
        if (n < 0 && errno == EINTR) continue;
        if (n < 0 || (n > 0 && !(p.revents & POLLIN))) { exit_status = 1; break; }
        if (n == 0) continue;
        int client = accept(fd, NULL, NULL);
        if (client < 0 && errno == EINTR) continue;
        if (client < 0) { perror("accept"); exit_status = 1; break; }
        serve_client(client, &s);
        close(client);
    }
    close(fd);
    pthread_mutex_lock(&s.mutex);
    s.stop = 1;
    pthread_cond_signal(&s.condition);
    pthread_mutex_unlock(&s.mutex);
    pthread_join(worker, NULL);
    pthread_cond_destroy(&s.condition);
    pthread_mutex_destroy(&s.mutex);
    fprintf(stderr, "Health server stopped\n");
    return exit_status;
invalid:
    usage(argv[0]); return 2;
}
