#define _POSIX_C_SOURCE 200809L
#include "monitor.h"
#include <ctype.h>
#include <errno.h>
#include <fcntl.h>
#include <inttypes.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

/* /proc counters are unsigned decimal values; scanf's unsigned conversions
 * also accept a sign, so explicitly reject negative/overflowing tokens. */
static int parse_counter(const char *p, const char **end, uint64_t *out)
{
    char *next;
    while (isspace((unsigned char)*p)) p++;
    if (!isdigit((unsigned char)*p)) return -1;
    errno = 0;
    uintmax_t value = strtoumax(p, &next, 10);
    if (errno || value > UINT64_MAX ||
        (*next && !isspace((unsigned char)*next))) return -1;
    *end = next;
    *out = (uint64_t)value;
    return 0;
}

int cpu_parse(const char *line, struct cpu_counters *out)
{
    uint64_t v[8] = {0}, total = 0, value;
    const char *p = line;
    if (strncmp(p, "cpu", 3) || !isspace((unsigned char)p[3])) return -1;
    p += 3;
    size_t n = 0;
    while (1) {
        while (isspace((unsigned char)*p)) p++;
        if (!*p) break;
        if (parse_counter(p, &p, &value) || n >= 10) return -1;
        if (n < 8) {
            if (UINT64_MAX - total < value) return -1;
            v[n] = value;
            total += value;
        }
        /* Fields 9 and 10 (guest and guest_nice) are already counted. */
        n++;
    }
    if (n < 4) return -1;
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
    char line[256];
    uint64_t total = 0, avail = 0, value;
    int found_total = 0, found_avail = 0, malformed = 0;
    if (!f) return -1;
    while (fgets(line, sizeof line, f)) {
        int is_total = strncmp(line, "MemTotal:", 9) == 0;
        int is_avail = strncmp(line, "MemAvailable:", 13) == 0;
        if (!is_total && !is_avail) continue;
        const char *end;
        if (parse_counter(line + (is_total ? 9 : 13), &end, &value)) {
            malformed = 1;
            break;
        }
        while (isspace((unsigned char)*end)) end++;
        if (strncmp(end, "kB", 2)) { malformed = 1; break; }
        end += 2;
        while (isspace((unsigned char)*end)) end++;
        if (*end || (is_total && found_total) || (is_avail && found_avail)) {
            malformed = 1;
            break;
        }
        if (is_total) { total = value; found_total = 1; }
        else { avail = value; found_avail = 1; }
    }
    if (ferror(f)) malformed = 1;
    fclose(f);
    if (malformed || !found_total || !found_avail || total == 0 || avail > total)
        return -1;
    *out = 100.0 * (double)(total - avail) / (double)total;
    return 0;
}

int uptime_read(const char *path, double *out)
{
    FILE *f = fopen(path, "r");
    char line[256], *end;
    if (!f) return -1;
    int ok = fgets(line, sizeof line, f) != NULL;
    fclose(f);
    if (!ok) return -1;
    errno = 0;
    double value = strtod(line, &end);
    if (errno || end == line || (*end && !isspace((unsigned char)*end)) ||
        !isfinite(value) || value < 0) return -1;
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
    if (!isfinite(sample->cpu_percent) || sample->cpu_percent < 0 ||
        sample->cpu_percent > 100 || !isfinite(sample->memory_percent) ||
        sample->memory_percent < 0 || sample->memory_percent > 100 ||
        !isfinite(sample->uptime_seconds) || sample->uptime_seconds < 0) return -1;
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
    int fd = open(path, O_WRONLY | O_APPEND | O_CREAT | O_CLOEXEC | O_NOFOLLOW | O_NONBLOCK,
                  S_IRUSR | S_IWUSR | S_IRGRP);
    if (fd < 0) return -1;
    if (fstat(fd, &st) != 0 || !S_ISREG(st.st_mode)) {
        close(fd); errno = EINVAL; return -1;
    }
    if (st.st_size < 0 || (uintmax_t)st.st_size > maximum - len) {
        if (close(fd) != 0) return -1;
        if (rename(path, rotated) != 0) return -1;
        fd = open(path, O_WRONLY | O_APPEND | O_CREAT | O_EXCL |
                  O_CLOEXEC | O_NOFOLLOW | O_NONBLOCK, S_IRUSR | S_IWUSR | S_IRGRP);
        if (fd < 0) return -1;
    }
    size_t written = 0;
    while (written < len) {
        ssize_t rc = write(fd, line + written, len - written);
        if (rc < 0 && errno == EINTR) continue;
        if (rc <= 0) { int e = rc == 0 ? EIO : errno; close(fd); errno = e; return -1; }
        written += (size_t)rc;
    }
    return close(fd);
}
