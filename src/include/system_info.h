#ifndef SYSTEM_INFO_H
#define SYSTEM_INFO_H
typedef struct{
  unsigned long uptime;
  unsigned long memtotal;
  unsigned long memfree;
}SysData;
SysData get_system_info(struct ubus_context *ctx);
#endif