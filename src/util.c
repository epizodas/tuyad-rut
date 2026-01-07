#include "cJSON.h"
#include <stdlib.h>
#include <syslog.h>
#include "./include/system_info.h"

char *json_message(SysData sysdata){
  cJSON *json = cJSON_CreateObject();
  if (!json){
    syslog(LOG_USER | LOG_INFO, "failed at cJSON_CreateObject()");
    return NULL;
  }
  cJSON_AddNumberToObject(json, "uptime", (double)sysdata.uptime);
  cJSON_AddNumberToObject(json, "memory_total", (double)sysdata.memtotal);
  cJSON_AddNumberToObject(json, "memory_free", (double)sysdata.memfree);
  char *msg = cJSON_PrintUnformatted(json);
  cJSON_Delete(json);
  if (!msg){
    syslog(LOG_USER | LOG_INFO, "failed at cJSON_PrintUnformatted()");
    return NULL;
  }
  return msg;
}