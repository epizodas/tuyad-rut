#ifndef CPU_STAT_H
#define CPU_STAT_H
typedef struct cpu_stats {
    unsigned long user;
    unsigned long nice;
    unsigned long system;
    unsigned long idle;
    unsigned long iowait;
    unsigned long irq;
    unsigned long softirq;
    unsigned long steal;
    unsigned long guest;
    unsigned long guest_nice;
} cpu_stats_t;
void read_cpu_stats(struct cpu_stats *stats);
double calculate_cpu_usage(struct cpu_stats *prev, struct cpu_stats *curr);
#endif