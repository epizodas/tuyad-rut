#include "mqtt_client_interface.h"
#include "system_interface.h"
#include "tuya_cacert.h"
#include "tuya_error_code.h"
#include "tuya_log.h"
#include "tuyalink_core.h"

#include <stdbool.h>
#include <stdlib.h>
#include <syslog.h>
#include "../include/tuya.h"

static char *parse_action_text(const char *json_str) {
  if (!json_str)
    return NULL;

  cJSON *root = cJSON_Parse(json_str);
  if (!root)
    return NULL;

  cJSON *params = cJSON_GetObjectItem(root, "inputParams");
  if (!cJSON_IsObject(params)) {
    cJSON_Delete(root);
    return NULL;
  }

  cJSON *text = cJSON_GetObjectItem(params, "text");
  if (!cJSON_IsString(text)) {
    cJSON_Delete(root);
    return NULL;
  }
  static char result[1024];
  result[0] = '\0';
  strncpy(result, text->valuestring, sizeof(result) - 1);
  result[sizeof(result) - 1] = '\0';
  cJSON_Delete(root);
  return result;
}

static void action_log(const char *filename, const char *text) {
  if (!filename || !text)
    return;

  char path[256];
  snprintf(path, sizeof(path), "/tmp/%s", filename);

  FILE *file = fopen(path, "a+");
  if (!file) {
    syslog(LOG_USER | LOG_INFO, "failed to open file at %s", path);
    return;
  }
  fprintf(file, "%s\n", text);
  fclose(file);
}

static void on_connected(tuya_mqtt_context_t *context, void *user_data) {
  TY_LOGI("on connected");
}

static void on_disconnect(tuya_mqtt_context_t *context, void *user_data) {
  TY_LOGI("on disconnect");
}

static void on_messages(tuya_mqtt_context_t *context, void *user_data,
                        const tuyalink_message_t *msg) {
  TY_LOGI("on message id:%s, type:%d, code:%d", msg->msgid, msg->type,
          msg->code);
  if (msg->type == THING_TYPE_ACTION_EXECUTE) {
    char *text = parse_action_text(msg->data_string);
    if (text) {
      TY_LOGI("action received parameter: %s", text);
      syslog(LOG_USER | LOG_INFO, "action received parameter: %s", text);
      action_log("tuya_action.log", text);
    } else {
      TY_LOGI("failed to parse action text");
    }
  }
}

void free_client(tuya_mqtt_context_t *client) {
  if (!client) return;
  tuya_mqtt_disconnect(client);
  tuya_mqtt_deinit(client);
  syslog(LOG_USER | LOG_INFO, "tuya client disconnected");
  closelog();
}

tuya_mqtt_context_t *init_tuya(char *device_id, char *device_secret) {
  int ret = OPRT_OK;
  tuya_mqtt_context_t *client = malloc(sizeof(tuya_mqtt_context_t));
  if (!client)
    return NULL;

  ret = tuya_mqtt_init(
      client, &(const tuya_mqtt_config_t){.host = "m1.tuyacn.com",
                                          .port = 8883,
                                          .cacert = tuya_cacert_pem,
                                          .cacert_len = sizeof(tuya_cacert_pem),
                                          .device_id = device_id,
                                          .device_secret = device_secret,
                                          .keepalive = 100,
                                          .timeout_ms = 2000,
                                          .on_connected = on_connected,
                                          .on_disconnect = on_disconnect,
                                          .on_messages = on_messages});
  if (ret != OPRT_OK) {
    syslog(LOG_USER | LOG_ERR, "tuya_mqtt_init failed: %d", ret);
    free_client(client);
    free(client);
    return NULL;
  }

  ret = tuya_mqtt_connect(client);
  if (ret != OPRT_OK) {
    syslog(LOG_USER | LOG_ERR, "tuya_mqtt_connect failed: %d", ret);
    free_client(client);
    free(client);
    return NULL;
  }

  return client;
}

void send_data(tuya_mqtt_context_t *client, char *msg) {
  tuyalink_thing_property_report(client, NULL, msg);
  syslog(LOG_USER | LOG_INFO, "message sent: %s", msg);
  return;
}