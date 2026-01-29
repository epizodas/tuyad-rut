#ifndef SYSTEM_INFO_H
#define SYSTEM_INFO_H
void call_esp_monitor(struct ubus_context *ctx, char *path, char *method,
                      struct blob_attr *in, void *priv);
#endif