#include "tuyalink_core.h"
#include "cJSON.h"
#include <stdio.h>
#include <stdlib.h>
#include <syslog.h>
#include <sys/sysinfo.h>
#include "../include/net_if.h"
#include "../include/cpu_stat.h"
#include "../include/tuya.h"

cJSON *memory_info() {
  struct sysinfo info;
  if (sysinfo(&info) != 0) {
    syslog(LOG_USER | LOG_INFO, "sysinfo failed in memory_info()");
    return NULL;
  }
  unsigned int mem_unit = info.mem_unit;
  double total_ram_gb = info.totalram * mem_unit / (1024.0 * 1024.0 * 1024.0);
  double free_ram_gb = info.freeram * mem_unit / (1024.0 * 1024.0 * 1024.0);

  char t_ram[8];
  char f_ram[8];
  snprintf(t_ram, sizeof(t_ram), "%.2fGB", total_ram_gb);
  snprintf(f_ram, sizeof(f_ram), "%.2fGB", free_ram_gb);

  cJSON *mem_obj = cJSON_CreateObject();
  if (!mem_obj)
    return NULL;

  cJSON_AddStringToObject(mem_obj, "total_ram", t_ram);
  cJSON_AddStringToObject(mem_obj, "free_ram", f_ram);

  return mem_obj;
}

cJSON *system_uptime() {
  struct sysinfo info;
  if (sysinfo(&info) != 0) {
    syslog(LOG_USER | LOG_INFO, "sysinfo failed in system_uptime()");
    return NULL;
  }
  long seconds = info.uptime;
  long day = seconds / (60 * 60 * 24);
  long hour = (seconds % (60 * 60 * 24)) / (60 * 60);
  long minute = (seconds % (60 * 60)) / 60;
  long second = seconds % 60;
  char uptime_str[32];
  snprintf(uptime_str, sizeof(uptime_str), "%ldd %ldh %ldmin %ldsec", day,
           hour, minute, second);

  cJSON *upt_obj = cJSON_CreateObject();
  if (!upt_obj) return NULL;

  cJSON_AddStringToObject(upt_obj, "system_uptime", uptime_str);
  return upt_obj;
}

cJSON *network_interfaces() {
  struct net_interface *list = NULL;
  build_net_interface_list(&list);
  cJSON *ifs_array = cJSON_CreateArray();
  if (!ifs_array) {
    free_list(&list);
    return NULL;
  }

  struct net_interface *temp = list;
  while (temp) {
    cJSON *entry = cJSON_CreateObject();
    cJSON_AddStringToObject(entry, "name", temp->name);
    cJSON_AddStringToObject(entry, "ip", temp->ip_address);
    cJSON_AddStringToObject(entry, "netmask", temp->netmask);
    cJSON_AddNumberToObject(entry, "tx", temp->tx_bytes);
    cJSON_AddNumberToObject(entry, "rx", temp->rx_bytes);
    cJSON_AddItemToArray(ifs_array, entry);
    temp = temp->next;
  }

  free_list(&list);
  return ifs_array;
}

cJSON *cpu_usage() {
  struct cpu_stats stats1, stats2;
  double usage;
  read_cpu_stats(&stats1);
  usleep(100000);
  read_cpu_stats(&stats2);
  usage = calculate_cpu_usage(&stats1, &stats2);

  cJSON *cpu_obj = cJSON_CreateObject();
  if (!cpu_obj)
    return NULL;
  char usage_str[16];
  snprintf(usage_str, sizeof(usage_str), "%.2f%%", usage);
  cJSON_AddStringToObject(cpu_obj, "cpu_usage", usage_str);

  return cpu_obj;
}

void collect_and_send(tuya_mqtt_context_t *client) {
  cJSON *mem = memory_info();
  cJSON *upt = system_uptime();
  cJSON *ifs = network_interfaces();
  cJSON *cpu = cpu_usage();

  cJSON *root = cJSON_CreateObject();
  cJSON *data = cJSON_CreateObject();
  cJSON_AddItemToObject(root, "data", data);

  if (mem)
    cJSON_AddItemToObject(data, "memory", mem);
  if (upt)
    cJSON_AddItemToObject(data, "uptime", upt);
  if (cpu)
    cJSON_AddItemToObject(data, "cpu", cpu);
  if (ifs)
    cJSON_AddItemToObject(data, "interfaces", ifs);

  char *msg = cJSON_PrintUnformatted(root);
  if (msg) {
    send_data(client, msg);
    free(msg);
  }
  cJSON_Delete(root);
}