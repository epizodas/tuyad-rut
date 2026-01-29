#ifndef TUYA_H
#define TUYA_H
#include "context.h"
#include "tuyalink_core.h"
tuya_mqtt_context_t *init_tuya(app_context *app, char *device_id, char *device_secret);
void free_client(tuya_mqtt_context_t **client);
void send_data(tuya_mqtt_context_t *client, char *msg);
#endif