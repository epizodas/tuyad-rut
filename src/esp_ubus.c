#include <libubox/blobmsg_json.h>
#include <libubus.h>
#include <sys/syslog.h>
#include <syslog.h>
#include "./include/esp_ubus.h"
#include "./include/context.h"
#include "include/tuya.h"

static void handle_cb(struct ubus_request *req, int type,
                      struct blob_attr *msg) {
  if (!msg)
    return;
  app_context *app = (app_context *)req->priv;
  char *response = blobmsg_format_json(msg, true);
  send_data(app->tuya_client, response);
  free(response);
}

void call_esp_monitor(struct ubus_context *ctx, char *path, char *method,
                      struct blob_attr *in, void *priv) {
  uint32_t id;
  int ret;

  if (ubus_lookup_id(ctx, path, &id) == 0) {
    struct ubus_request req;
    ret = ubus_invoke_async(ctx, id, method, in, &req);
    if (ret == 0) {
      req.data_cb = handle_cb;
      req.priv = priv;
      ubus_complete_request(ctx, &req, 10000);
    } else {
      syslog(LOG_ERR, "ubus_invoke_async failed: %s", ubus_strerror(ret));
    }
  } else {
    syslog(LOG_USER | LOG_ERR, "Ubus path [%s] not found", path);
  }
}