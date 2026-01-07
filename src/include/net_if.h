#ifndef NET_IF_H
#define NET_IF_H
#define LEN 64
struct net_interface {
  char name[LEN];
  char ip_address[LEN];
  char netmask[LEN];
  unsigned long tx_bytes;
  unsigned long rx_bytes;
  struct net_interface *next;
};
void build_net_interface_list(struct net_interface **list);
int free_list(struct net_interface **list);
#endif