#ifndef HEALTH_MONITOR_H
#define HEALTH_MONITOR_H
#include <stddef.h>
#include <stdint.h>

struct cpu_counters {
    uint64_t total, idle;
};

struct health_sample {
    double cpu_percent, memory_percent, uptime_seconds;
    char timestamp[32];
};

/* Return zero on success, -1 on malformed data or I/O failure. */
int cpu_parse(const char *line, struct cpu_counters *out);
int cpu_read(const char *path, struct cpu_counters *out);
int cpu_percent(struct cpu_counters prev, struct cpu_counters next, double *out);
int memory_read(const char *path, double *out);
int uptime_read(const char *path, double *out);
int sample_collect(struct cpu_counters *prev, struct health_sample *out);
int sample_json(const struct health_sample *sample, char *buf, size_t len);
int log_append(const char *path, const char *line, size_t maximum);
#endif
