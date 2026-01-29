#include "./include/util.h"
#include <libubox/blob.h>
#include <libubox/blobmsg.h>
#include <libubox/blobmsg_json.h>
#include <stdlib.h>
#include <syslog.h>

char *json_message(SysData sysdata) {
  struct blob_buf b = {0};
  blob_buf_init(&b, 0);

  blobmsg_add_u32(&b, "uptime", sysdata.uptime);
  blobmsg_add_u32(&b, "memory_total", sysdata.memtotal);
  blobmsg_add_u32(&b, "memory_free", sysdata.memfree);

  char *msg = blobmsg_format_json(b.head, true);

  blob_buf_free(&b);
  return msg;
}

enum { THING_METHOD, THING_PARAMS, __THING_MAX };

static const struct blobmsg_policy thing_policy[__THING_MAX] = {
    [THING_METHOD] = {.name = "actionCode", .type = BLOBMSG_TYPE_STRING},
    [THING_PARAMS] = {.name = "inputParams", .type = BLOBMSG_TYPE_TABLE},
};

enum { PORT, PIN, SENSOR, MODEL, __ESP_MAX };

static const struct blobmsg_policy esp_policy[__ESP_MAX] = {
    [PORT] = {.name = "port", .type = BLOBMSG_TYPE_STRING},
    [PIN] = {.name = "pin", .type = BLOBMSG_TYPE_INT32},
    [SENSOR] = {.name = "sensor", .type = BLOBMSG_TYPE_STRING},
    [MODEL] = {.name = "model", .type = BLOBMSG_TYPE_STRING},
};

static int parse_inner_params(struct blob_buf *b, struct blob_attr *params_attr) {
    struct blob_attr *tb[__ESP_MAX];
    blobmsg_parse(esp_policy, __ESP_MAX, tb, blobmsg_data(params_attr), blobmsg_len(params_attr));
    if (!tb[PORT] || !tb[PIN]) {
        syslog(LOG_ERR, "missing mandatory port or pin in inputParams");
        return -1;
    }
    blobmsg_add_string(b, "port", blobmsg_get_string(tb[PORT]));
    blobmsg_add_u32(b, "pin", blobmsg_get_u32(tb[PIN]));
    if (tb[SENSOR])
        blobmsg_add_string(b, "sensor", blobmsg_get_string(tb[SENSOR]));
    if (tb[MODEL])
        blobmsg_add_string(b, "model", blobmsg_get_string(tb[MODEL]));
    return 0;
}

int parse_action_to_blob(struct blob_buf *b, char *method_out, size_t method_len, char *json_raw) {
    struct blob_buf temp_b = {0};
    struct blob_attr *tb[__THING_MAX];
    int status = -1;
    blob_buf_init(&temp_b, 0);
    
    if (!blobmsg_add_json_from_string(&temp_b, json_raw)) {
        syslog(LOG_ERR, "invalid JSON string received");
        goto cleanup;
    }

    blobmsg_parse(thing_policy, __THING_MAX, tb, blobmsg_data(temp_b.head), blobmsg_len(temp_b.head));
    strncpy(method_out, blobmsg_get_string(tb[THING_METHOD]), method_len - 1);

    if (strcmp(method_out, "devices") == 0) {
        status = 0;
        goto cleanup;
    }

    if (!tb[THING_PARAMS]) {
        syslog(LOG_ERR, "method '%s' requires inputParams, but none found", method_out);
        goto cleanup;
    }

    if (parse_inner_params(b, tb[THING_PARAMS]) != 0) {
        goto cleanup;
    }

    status = 0;

cleanup:
    blob_buf_free(&temp_b);
    return status;
}