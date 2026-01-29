#include "mqtt_client_interface.h"
#include "system_interface.h"
#include "./include/tuya_cacert.h"
#include "tuya_error_code.h"
#include "tuya_log.h"

#include <libubox/blobmsg_json.h>
#include <stdbool.h>
#include <stdlib.h>
#include <syslog.h>
#include "./include/tuya.h"
#include "./include/esp_ubus.h"
#include "./include/util.h"
#include "./include/context.h"

static app_context *g_app_ptr = NULL;

static void on_connected(tuya_mqtt_context_t *context, void *user_data) {
  syslog(LOG_USER | LOG_INFO, "connected");
}

static void on_disconnect(tuya_mqtt_context_t *context, void *user_data) {
  syslog(LOG_USER | LOG_INFO, "disconnected");
}

static void on_messages(tuya_mqtt_context_t *context, void *user_data,
                        const tuyalink_message_t *msg) {
  app_context *app = g_app_ptr;

  if (app == NULL) {
    syslog(LOG_ERR, "global app context is NULL");
    return;
  }

  if (msg->type == THING_TYPE_ACTION_EXECUTE) {
    char method_name[64];
    struct blob_buf b = {0};
    blob_buf_init(&b, 0);

    if (parse_action_to_blob(&b, method_name, sizeof(method_name),
                             msg->data_string) == 0) {
      call_esp_monitor(app->ubus_ctx, app->ubus_path, method_name, b.head, app);
    } else {
      syslog(LOG_ERR, "failed to parse action JSON: %s", msg->data_string);
    }

    blob_buf_free(&b);
  }
}

void free_client(tuya_mqtt_context_t **client) {
  if (!client || !*client) return;
  tuya_mqtt_disconnect(*client);
  tuya_mqtt_deinit(*client);
  free(*client);
  *client = NULL;
  syslog(LOG_USER | LOG_INFO, "tuya client disconnected and memory freed");
}

tuya_mqtt_context_t *init_tuya(app_context *app, char *device_id, char *device_secret) {
  int ret = OPRT_OK;
  tuya_mqtt_context_t *client = malloc(sizeof(tuya_mqtt_context_t));
  if (!client)
    return NULL;
  
  g_app_ptr = app;
  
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
                                          .on_messages = on_messages
                                        });
  if(ret != OPRT_OK){
    syslog(LOG_USER | LOG_ERR, "tuya_mqtt_init failed with error %d", ret);
    free(client);
    return NULL;
  }

  ret = tuya_mqtt_connect(client);
  if (ret != OPRT_OK) {
    syslog(LOG_USER | LOG_ERR, "tuya_mqtt_connect failed with error %d", ret);
    tuya_mqtt_deinit(client); 
    free(client);
    return NULL;
  }

  return client;
}

void send_data(tuya_mqtt_context_t *client, char *msg) {
  tuyalink_thing_property_report(client, NULL, msg);
  syslog(LOG_USER | LOG_INFO, "message sent to tuya: %s", msg);
  return;
}