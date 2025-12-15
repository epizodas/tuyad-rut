#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <syslog.h>
#include <sys/types.h>
#include "../include/cpu_stat.h"

void read_cpu_stats(struct cpu_stats *stats) {
  FILE *fp = fopen("/proc/stat", "r");
  if (fp == NULL) {
    syslog(LOG_USER | LOG_INFO, "Failed to open /proc/stat");
    exit(EXIT_FAILURE);
  }
  if (fscanf(fp, "cpu %lu %lu %lu %lu %lu %lu %lu %lu %lu %lu", &stats->user,
             &stats->nice, &stats->system, &stats->idle, &stats->iowait,
             &stats->irq, &stats->softirq, &stats->steal, &stats->guest,
             &stats->guest_nice) != 10) {
    syslog(LOG_USER | LOG_INFO, "Error reading CPU fields from /proc/stat\n");
    fclose(fp);
    exit(EXIT_FAILURE);
  }
  fclose(fp);
}

double calculate_cpu_usage(struct cpu_stats *prev, struct cpu_stats *curr) {
  unsigned long prev_total = prev->user + prev->nice + prev->system +
                             prev->idle + prev->iowait + prev->irq +
                             prev->softirq + prev->steal;
  unsigned long curr_total = curr->user + curr->nice + curr->system +
                             curr->idle + curr->iowait + curr->irq +
                             curr->softirq + curr->steal;

  unsigned long total_delta = curr_total - prev_total;

  unsigned long idle_delta = curr->idle - prev->idle;

  unsigned long busy_delta = total_delta - idle_delta;

  if (total_delta == 0) {
    return 0.0;
  }

  return ((double)busy_delta / (double)total_delta) * 100.0;
}