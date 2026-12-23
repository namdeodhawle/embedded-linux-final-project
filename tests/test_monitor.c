#define _POSIX_C_SOURCE 200809L
#include "monitor.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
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
    puts("PASS: memory calculation and invalid fields");
    put_text(path, "123.45 22.1\n");
    assert(uptime_read(path, &percent) == 0 && fabs(percent - 123.45) < 0.001);
    put_text(path, "nan 0.0\n");
    assert(uptime_read(path, &percent) == -1);
    puts("PASS: uptime parsing and non-finite input");
    assert(unlink(path) == 0);
    struct health_sample sample = {.cpu_percent=12.5, .memory_percent=33.25,
        .uptime_seconds=3600.0, .timestamp="2026-01-01T00:00:00Z"};
    char buf[256];
    assert(sample_json(&sample, buf, sizeof buf) > 0);
    assert(strstr(buf, "\"cpu_percent\":12.50"));
    assert(sample_json(&sample, buf, 5) == -1);
    puts("PASS: JSON serialization and bounded output");
    return 0;
}
