#ifndef UTIL_H
#define UTIL_H
#include "system_info.h"
#include <libubox/blobmsg.h>
#include <stddef.h>
int parse_action_to_blob(struct blob_buf *b, char *method_out,
                         size_t method_len, char *json_raw);
#endif