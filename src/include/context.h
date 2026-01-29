#ifndef CONTEXT_H
#define CONTEXT_H
#include <libubus.h>
#include "tuyalink_core.h"
typedef struct {
    struct ubus_context *ubus_ctx;
    char *ubus_path;
    tuya_mqtt_context_t *tuya_client;
} app_context;
#endif