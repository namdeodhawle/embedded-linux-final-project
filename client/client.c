#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <netdb.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

int main(int argc, char **argv)
{
    if (argc != 3) {
        fprintf(stderr, "Usage: %s HOST PORT\n", argv[0]);
        return 2;
    }
    struct addrinfo hints = {.ai_family = AF_INET, .ai_socktype = SOCK_STREAM},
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
        if (connect(fd, a->ai_addr, a->ai_addrlen) == 0) break;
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
        if (memchr(response, '\n', used)) break;
    }
    close(fd);
    response[used] = '\0';
    if (!used || !memchr(response, '\n', used)) {
        fprintf(stderr, "Missing complete response\n"); return 1;
    }
    if (response[0] != '{') { fputs(response, stderr); return 1; }
    fputs(response, stdout);
    return 0;
}
