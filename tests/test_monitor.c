#define _POSIX_C_SOURCE 200809L
#include "monitor.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

static void put_text(const char *path, const char *contents)
{
    FILE *f = fopen(path, "w");
    assert(f);
    assert(fputs(contents, f) >= 0);
    assert(fclose(f) == 0);
}

int main(void)
{
    struct cpu_counters first, second;
    double percent;
    assert(cpu_parse("cpu 100 0 50 850 0 0 0 0 5 5", &first) == 0);
    assert(first.total == 1000 && first.idle == 850);
    assert(cpu_parse("cpu 130 0 70 900 0 0 0 0", &second) == 0);
    assert(cpu_percent(first, second, &percent) == 0);
    assert(fabs(percent - 50.0) < 0.001);
    assert(cpu_percent(second, first, &percent) == -1);
    assert(cpu_percent(second, second, &percent) == -1);
    assert(cpu_parse("cpu0 1 2 3 4", &first) == -1);
    assert(cpu_parse("cpu 1 2", &first) == -1);
    assert(cpu_parse("cpu -1 2 3 4", &first) == -1);
    assert(cpu_parse("cpu 18446744073709551616 0 0 0", &first) == -1);
    assert(cpu_parse("cpu 18446744073709551615 1 0 0", &first) == -1);
    assert(cpu_parse("cpu 1 2 3 4 broken", &first) == -1);
    assert(cpu_parse("cpu 1 2 3 4 5 6 7 8 9 10 11", &first) == -1);
    assert(cpu_parse("cpu 1 2 3 4 5 6 7 8 9 10", &first) == 0);
    assert(first.total == 36 && first.idle == 9);
    puts("PASS: strict counter tokens, overflow and guest accounting");
    puts("PASS: CPU aggregate counters, delta, reset and malformed input");

    char path[] = "/tmp/health-monitor-unit-XXXXXX";
    int fd = mkstemp(path);
    assert(fd >= 0);
    assert(close(fd) == 0);
    put_text(path, "MemTotal: 1000 kB\nMemAvailable: 250 kB\n");
    assert(memory_read(path, &percent) == 0 && fabs(percent - 75.0) < 0.001);
    put_text(path, "MemTotal: 1000 kB\nMemAvailable: 1100 kB\n");
    assert(memory_read(path, &percent) == -1);
    put_text(path, "MemTotal: 1000 kB\n");
    assert(memory_read(path, &percent) == -1);
    put_text(path, "MemTotal: 1000 kB\nMemAvailable: -1 kB\n");
    assert(memory_read(path, &percent) == -1);
    put_text(path, "MemTotal: 1000 MB\nMemAvailable: 10 kB\n");
    assert(memory_read(path, &percent) == -1);
    put_text(path, "MemTotal: 1000 kB\nMemTotal: 2000 kB\nMemAvailable: 100 kB\n");
    assert(memory_read(path, &percent) == -1);
    put_text(path, "MemTotal: 1000 kB\nMemAvailable: 0 kB\n");
    assert(memory_read(path, &percent) == 0 && percent == 100.0);
    puts("PASS: negative, duplicate, wrong-unit and zero-available memory counters");
    puts("PASS: memory calculation and invalid fields");
    put_text(path, "123.45 22.1\n");
    assert(uptime_read(path, &percent) == 0 && fabs(percent - 123.45) < 0.001);
    put_text(path, "nan 0.0\n");
    assert(uptime_read(path, &percent) == -1);
    put_text(path, "12x 0.0\n");
    assert(uptime_read(path, &percent) == -1);
    put_text(path, "-12.0 0.0\n");
    assert(uptime_read(path, &percent) == -1);
    puts("PASS: uptime rejects malformed and negative input");
    puts("PASS: uptime parsing and non-finite input");
    assert(unlink(path) == 0);
    struct health_sample sample = {.cpu_percent=12.5, .memory_percent=33.25,
        .uptime_seconds=3600.0, .timestamp="2026-01-01T00:00:00Z"};
    char buf[256];
    assert(sample_json(&sample, buf, sizeof buf) > 0);
    assert(strstr(buf, "\"cpu_percent\":12.50"));
    assert(sample_json(&sample, buf, 5) == -1);
    puts("PASS: JSON serialization and bounded output");
    sample.cpu_percent = NAN;
    assert(sample_json(&sample, buf, sizeof buf) == -1);
    sample.cpu_percent = 101.0;
    assert(sample_json(&sample, buf, sizeof buf) == -1);
    puts("PASS: JSON rejects non-finite and out-of-range metrics");

    /* Small deterministic log fixture: rotation retains the latest files. */
    char dir[] = "/tmp/health-log-unit-XXXXXX";
    assert(mkdtemp(dir));
    char log[128], old[128], link[128], missing[128], pipe[128];
    assert(snprintf(log, sizeof log, "%s/health.log", dir) > 0);
    assert(snprintf(old, sizeof old, "%s/health.log.1", dir) > 0);
    assert(snprintf(link, sizeof link, "%s/link", dir) > 0);
    assert(snprintf(missing, sizeof missing, "%s/missing/log", dir) > 0);
    assert(snprintf(pipe, sizeof pipe, "%s/pipe", dir) > 0);
    struct stat st;
    assert(log_append(log, "aaa\n", 8) == 0);
    assert(log_append(log, "bbb\n", 8) == 0);
    assert(stat(log, &st) == 0 && st.st_size == 8);
    assert(access(old, F_OK) == -1);
    assert(log_append(log, "ccc\n", 8) == 0);
    assert(stat(old, &st) == 0 && st.st_size == 8);
    assert(stat(log, &st) == 0 && st.st_size == 4);
    assert(log_append(log, "ddd\n", 8) == 0);
    assert(log_append(log, "eee\n", 8) == 0);
    FILE *f = fopen(old, "r");
    assert(f && fgets(buf, sizeof buf, f) && strcmp(buf, "ccc\n") == 0);
    assert(fgets(buf, sizeof buf, f) && strcmp(buf, "ddd\n") == 0);
    assert(fclose(f) == 0);
    assert(log_append(log, "too long!\n", 8) == -1);
    assert(stat(log, &st) == 0 && st.st_size == 4);
    assert(symlink(log, link) == 0);
    assert(log_append(link, "bad\n", 8) == -1);
    assert(log_append(missing, "bad\n", 8) == -1);
    assert(mkfifo(pipe, 0600) == 0);
    assert(log_append(pipe, "bad\n", 8) == -1);
    assert(unlink(pipe) == 0 && unlink(link) == 0 && unlink(log) == 0 &&
           unlink(old) == 0 && rmdir(dir) == 0);
    puts("PASS: exact log boundary, repeated rotation and oversized-record rejection");
    puts("PASS: log errors for symlink, missing directory and FIFO");
    return 0;
}
