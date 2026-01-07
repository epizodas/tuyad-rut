#include <libubox/blobmsg_json.h>
#include <libubus.h>
#include "cJSON.h"
#include <stdlib.h>
#include <syslog.h>
#include "./include/system_info.h"

enum {
  TOTAL_MEMORY,
  FREE_MEMORY,
  __MEMORY_MAX,
};

enum {
  UPTIME,
  MEMORY_DATA,
  __INFO_MAX,
};

static const struct blobmsg_policy memory_policy[__MEMORY_MAX] = {
    [TOTAL_MEMORY] = {.name = "total", .type = BLOBMSG_TYPE_INT64},
    [FREE_MEMORY] = {.name = "free", .type = BLOBMSG_TYPE_INT64},
};

static const struct blobmsg_policy info_policy[__INFO_MAX] = {
    [UPTIME] = {.name = "uptime", .type = BLOBMSG_TYPE_INT32},
    [MEMORY_DATA] = {.name = "memory", .type = BLOBMSG_TYPE_TABLE},
};

static void board_cb(struct ubus_request *req, int type,
                     struct blob_attr *msg) {
  SysData *sysData = (SysData *)req->priv;

  struct blob_attr *tb[__INFO_MAX];
  struct blob_attr *memory[__MEMORY_MAX];

  blobmsg_parse(info_policy, __INFO_MAX, tb, blob_data(msg), blob_len(msg));

  if (tb[UPTIME]) {
    sysData->uptime = blobmsg_get_u32(tb[UPTIME]);
  }

  if (tb[MEMORY_DATA]) {
    blobmsg_parse(memory_policy, __MEMORY_MAX, memory,
                  blobmsg_data(tb[MEMORY_DATA]),
                  blobmsg_data_len(tb[MEMORY_DATA]));
    sysData->memtotal = blobmsg_get_u64(memory[TOTAL_MEMORY]);
    sysData->memfree = blobmsg_get_u64(memory[FREE_MEMORY]);
  }
}

SysData get_system_info(struct ubus_context *ctx) {
  uint32_t id;
  SysData sysdata = {0};
  if (ubus_lookup_id(ctx, "system", &id) ||
      ubus_invoke(ctx, id, "info", NULL, board_cb, &sysdata, 3000)) {
    syslog(LOG_USER | LOG_ERR, "failed to gather data through ubus");
    return sysdata;
  }
  return sysdata;
}