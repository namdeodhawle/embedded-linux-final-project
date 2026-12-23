#define _POSIX_C_SOURCE 200809L
#include "monitor.h"
#include <errno.h>
#include <fcntl.h>
#include <inttypes.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

int cpu_parse(const char *line, struct cpu_counters *out)
{
    uint64_t v[8] = {0}, total = 0;
    char name[16];
    int n = sscanf(line, "%15s %" SCNu64 " %" SCNu64 " %" SCNu64
        " %" SCNu64 " %" SCNu64 " %" SCNu64 " %" SCNu64 " %" SCNu64,
        name, &v[0], &v[1], &v[2], &v[3], &v[4], &v[5], &v[6], &v[7]);
    if (n < 5 || strcmp(name, "cpu") != 0) return -1;
    for (int i = 0; i < 8; i++) {
        if (UINT64_MAX - total < v[i]) return -1;
        total += v[i];
    }
    out->total = total;
    out->idle = v[3] + v[4];
    return 0;
}

int cpu_read(const char *path, struct cpu_counters *out)
{
    char line[512];
    FILE *f = fopen(path, "r");
    if (!f) return -1;
    int rc = fgets(line, sizeof line, f) ? cpu_parse(line, out) : -1;
    fclose(f);
    return rc;
}

int cpu_percent(struct cpu_counters prev, struct cpu_counters next, double *out)
{
    if (next.total <= prev.total || next.idle < prev.idle) return -1;
    uint64_t total = next.total - prev.total, idle = next.idle - prev.idle;
    if (idle > total) return -1;
    *out = 100.0 * (double)(total - idle) / (double)total;
    return 0;
}

int memory_read(const char *path, double *out)
{
    FILE *f = fopen(path, "r");
    char line[256], key[64], unit[16];
    uint64_t total = 0, avail = 0, value;
    int found_total = 0, found_avail = 0;
    if (!f) return -1;
    while (fgets(line, sizeof line, f)) {
        if (sscanf(line, "%63[^:]: %" SCNu64 " %15s", key, &value, unit) != 3 ||
            strcmp(unit, "kB") != 0) continue;
        if (strcmp(key, "MemTotal") == 0) { total = value; found_total = 1; }
        if (strcmp(key, "MemAvailable") == 0) { avail = value; found_avail = 1; }
        if (found_total && found_avail) break;
    }
    fclose(f);
    if (!found_total || !found_avail || total == 0 || avail > total) return -1;
    *out = 100.0 * (double)(total - avail) / (double)total;
    return 0;
}

int uptime_read(const char *path, double *out)
{
    FILE *f = fopen(path, "r");
    double value;
    if (!f) return -1;
    int rc = fscanf(f, "%lf", &value);
    fclose(f);
    if (rc != 1 || !isfinite(value) || value < 0) return -1;
    *out = value;
    return 0;
}

int sample_collect(struct cpu_counters *prev, struct health_sample *out)
{
    struct cpu_counters next;
    struct health_sample sample;
    if (cpu_read("/proc/stat", &next) != 0) return -1;
    int rc = cpu_percent(*prev, next, &sample.cpu_percent);
    *prev = next;
    if (rc != 0 || memory_read("/proc/meminfo", &sample.memory_percent) != 0 ||
        uptime_read("/proc/uptime", &sample.uptime_seconds) != 0) return -1;
    time_t now = time(NULL);
    struct tm utc;
    if (now == (time_t)-1 || !gmtime_r(&now, &utc) ||
        strftime(sample.timestamp, sizeof sample.timestamp,
                 "%Y-%m-%dT%H:%M:%SZ", &utc) == 0) return -1;
    *out = sample;
    return 0;
}

int sample_json(const struct health_sample *sample, char *buf, size_t len)
{
    int n = snprintf(buf, len,
        "{\"timestamp\":\"%s\",\"cpu_percent\":%.2f,"
        "\"memory_percent\":%.2f,\"uptime_seconds\":%.2f}\n",
        sample->timestamp, sample->cpu_percent, sample->memory_percent,
        sample->uptime_seconds);
    return n >= 0 && (size_t)n < len ? n : -1;
}

int log_append(const char *path, const char *line, size_t maximum)
{
    const size_t len = strlen(line);
    struct stat st;
    char rotated[PATH_MAX];
    int n = snprintf(rotated, sizeof rotated, "%s.1", path);
    if (len > maximum || n < 0 || (size_t)n >= sizeof rotated) {
        errno = EINVAL; return -1;
    }
    int fd = open(path, O_WRONLY | O_APPEND | O_CREAT | O_CLOEXEC | O_NOFOLLOW,
                  S_IRUSR | S_IWUSR | S_IRGRP);
    if (fd < 0) return -1;
    if (fstat(fd, &st) != 0 || !S_ISREG(st.st_mode)) {
        close(fd); errno = EINVAL; return -1;
    }
    if (st.st_size < 0 || (uintmax_t)st.st_size > maximum - len) {
        if (close(fd) != 0) return -1;
        if (rename(path, rotated) != 0) return -1;
        fd = open(path, O_WRONLY | O_APPEND | O_CREAT | O_EXCL |
                  O_CLOEXEC | O_NOFOLLOW, S_IRUSR | S_IWUSR | S_IRGRP);
        if (fd < 0) return -1;
    }
    size_t written = 0;
    while (written < len) {
        ssize_t rc = write(fd, line + written, len - written);
        if (rc < 0 && errno == EINTR) continue;
        if (rc <= 0) { int e = errno; close(fd); errno = e; return -1; }
        written += (size_t)rc;
    }
    return close(fd);
}
