#include <libubox/blobmsg_json.h>
#include <libubus.h>
#include "cJSON.h"
#include <stdlib.h>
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

cJSON *get_system_info(struct ubus_context *ctx) {
  uint32_t id;
  SysData sysdata = {0};
  cJSON *sys_obj = cJSON_CreateObject();

  if (!sys_obj)
    return NULL;

  if (ubus_lookup_id(ctx, "system", &id) ||
      ubus_invoke(ctx, id, "info", NULL, board_cb, &sysdata, 3000)) {
    cJSON_Delete(sys_obj);
    return NULL;
  }

  cJSON_AddNumberToObject(sys_obj, "uptime", (double)sysdata.uptime);
  cJSON_AddNumberToObject(sys_obj, "memory_total", (double)sysdata.memtotal);
  cJSON_AddNumberToObject(sys_obj, "memory_free", (double)sysdata.memfree);

  return sys_obj;
}