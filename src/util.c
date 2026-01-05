#include "tuyalink_core.h"
#include "cJSON.h"
#include <libubus.h>
#include <stdlib.h>
#include <syslog.h>

#include "./include/system_info.h"
#include "./include/tuya.h"

void collect_and_send(tuya_mqtt_context_t *client) {

  struct ubus_context *ctx = ubus_connect(NULL);

  if (!ctx) {
    syslog(LOG_USER | LOG_ERR, "ubus_connect failed");
    return;
  }

  cJSON *root = cJSON_CreateObject();
  cJSON *system_info = get_system_info(ctx);

  if (system_info)
    cJSON_AddItemToObject(root, "system_info", system_info);

  char *msg = cJSON_PrintUnformatted(root);
  if (msg) {
    send_data(client, msg);
    free(msg);
  }

  cJSON_Delete(root);
  ubus_free(ctx);
}