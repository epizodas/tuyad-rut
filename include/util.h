#ifndef UTIL_H
#define UTIL_H
cJSON *memory_info();
cJSON *system_uptime();
cJSON *network_interfaces();
cJSON *cpu_usage();
void collect_and_send(tuya_mqtt_context_t *client);
#endif