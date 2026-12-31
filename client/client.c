#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <fcntl.h>
#include <poll.h>
#include <stdlib.h>
#include <time.h>
#include <netdb.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

/* Bound the TCP connection attempt, even when a target is unreachable. */
static int connect_timed(int fd, const struct sockaddr *addr, socklen_t len)
{
    int flags = fcntl(fd, F_GETFL, 0);
    if (flags < 0 || fcntl(fd, F_SETFL, flags | O_NONBLOCK) < 0) return -1;
    if (connect(fd, addr, len) < 0) {
        if (errno != EINPROGRESS) return -1;
        struct pollfd pfd = {.fd=fd, .events=POLLOUT};
        struct timespec start, now;
        if (clock_gettime(CLOCK_MONOTONIC, &start)) return -1;
        int rc;
        do {
            if (clock_gettime(CLOCK_MONOTONIC, &now)) return -1;
            long elapsed = (now.tv_sec-start.tv_sec)*1000L +
                           (now.tv_nsec-start.tv_nsec)/1000000L;
            if (elapsed >= 3000) { errno = ETIMEDOUT; return -1; }
            rc = poll(&pfd, 1, (int)(3000-elapsed));
        } while (rc < 0 && errno == EINTR);
        if (rc <= 0) { if (rc == 0) errno = ETIMEDOUT; return -1; }
        int error = 0;
        socklen_t size = sizeof error;
        if (getsockopt(fd, SOL_SOCKET, SO_ERROR, &error, &size)) return -1;
        if (error) { errno = error; return -1; }
    }
    return fcntl(fd, F_SETFL, flags);
}

int main(int argc, char **argv)
{
    if (argc != 3) {
        fprintf(stderr, "Usage: %s HOST PORT\n", argv[0]);
        return 2;
    }
    char *end;
    errno = 0;
    long port = strtol(argv[2], &end, 10);
    if (errno || end == argv[2] || *end || argv[2][0] < '0' ||
        argv[2][0] > '9' || port < 1 || port > 65535) {
        fprintf(stderr, "Invalid numeric port (1..65535)\n");
        return 2;
    }
    struct addrinfo hints = {.ai_family = AF_INET, .ai_socktype = SOCK_STREAM,
                             .ai_flags = AI_NUMERICSERV},
                    *result = NULL;
    int rc = getaddrinfo(argv[1], argv[2], &hints, &result);
    if (rc) { fprintf(stderr, "%s\n", gai_strerror(rc)); return 1; }
    int fd = -1;
    struct timeval timeout = {.tv_sec = 3, .tv_usec = 0};
    for (struct addrinfo *a = result; a; a = a->ai_next) {
        fd = socket(a->ai_family, a->ai_socktype, a->ai_protocol);
        if (fd < 0) continue;
        if (setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof timeout) ||
            setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof timeout)) {
            close(fd); fd = -1; continue;
        }
        if (connect_timed(fd, a->ai_addr, a->ai_addrlen) == 0) break;
        close(fd); fd = -1;
    }
    freeaddrinfo(result);
    if (fd < 0) { fprintf(stderr, "Connection failed\n"); return 1; }
    const char request[] = "STATUS\n";
    size_t sent = 0;
    while (sent < sizeof request - 1) {
        ssize_t n = send(fd, request + sent, sizeof request - 1 - sent, MSG_NOSIGNAL);
        if (n < 0 && errno == EINTR) continue;
        if (n <= 0) { perror("send"); close(fd); return 1; }
        sent += (size_t)n;
    }
    char response[512];
    size_t used = 0;
    while (used < sizeof response - 1) {
        ssize_t n = recv(fd, response + used, sizeof response - 1 - used, 0);
        if (n < 0 && errno == EINTR) continue;
        if (n < 0) { perror("recv"); close(fd); return 1; }
        if (n == 0) break;
        used += (size_t)n;
        char *newline = memchr(response, '\n', used);
        if (newline) {
            used = (size_t)(newline - response) + 1;
            break;
        }
    }
    close(fd);
    response[used] = '\0';
    if (!used || !memchr(response, '\n', used)) {
        fprintf(stderr, "Missing complete response\n"); return 1;
    }
    if (response[0] != '{' || used < 3 || response[used-2] != '}' ||
        memchr(response, '\0', used)) { fputs(response, stderr); return 1; }
    fputs(response, stdout);
    return 0;
}
