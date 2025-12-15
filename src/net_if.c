#include <arpa/inet.h>
#include <ifaddrs.h>
#include <linux/if_link.h>
#include <netdb.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <syslog.h>
#include "../include/net_if.h"
#define _GNU_SOURCE

static int add_to_list(struct net_interface **list,
                  struct net_interface *interface) {
  struct net_interface *temp = *list;
  if (temp == NULL) {
    *list = interface;
    return 0;
  }
  while (temp->next != NULL) {
    temp = temp->next;
  }
  temp->next = interface;
  return 0;
}

static struct net_interface *create_node(struct net_interface **list, char *name) {
  struct net_interface *new = (struct net_interface *)malloc(sizeof(struct net_interface));
  if (new == NULL) {
    syslog(LOG_USER | LOG_INFO, "malloc() failed inside create_node()!");
    return NULL;
  }
  memset(new, 0, sizeof(struct net_interface));
  strncpy(new->name, name, LEN-1);
  new->name[LEN-1] = '\0';
  new->next = NULL;
  add_to_list(list, new);
  return new;
}

static void handle_gni(struct net_interface *node, char *node_field,
               struct sockaddr *field, int family) {
  int val = getnameinfo(field,
                        (family == AF_INET) ? sizeof(struct sockaddr_in)
                                            : sizeof(struct sockaddr_in6),
                        node_field, LEN, NULL, 0, NI_NUMERICHOST);
  if (val != 0) {
    syslog(LOG_USER | LOG_INFO, "getnameinfo() failed on %s: %s.\n", node->name,
           gai_strerror(val));
    return;
  }
  if (family == AF_INET6) {
      char *scope_id_start = strchr(node_field, '%');
      if (scope_id_start != NULL) {
          *scope_id_start = '\0';
      }
  }
  return;
}

static unsigned long read_sys_file(const char *path) {
  FILE *f = fopen(path, "r");
  unsigned long value = 0;
  if (f) {
    if (fscanf(f, "%lu", &value) != 1) {
      value = 0;
    }
    fclose(f);
  }
  return value;
}

static void collect_tx_rx_stats(char *name, unsigned long *tx, unsigned long *rx) {
  char path_buffer[256];

  snprintf(path_buffer, sizeof(path_buffer),
           "/sys/class/net/%s/statistics/tx_bytes", name);
  *tx = read_sys_file(path_buffer);

  snprintf(path_buffer, sizeof(path_buffer),
           "/sys/class/net/%s/statistics/rx_bytes", name);
  *rx = read_sys_file(path_buffer);
}


void build_net_interface_list(struct net_interface **list) {
  struct ifaddrs *ifaddr, *ifa;
  int family;

  if(getifaddrs(&ifaddr) == -1){
    syslog(LOG_USER | LOG_INFO, "getifaddrs() failed!");
    return;
  }

  for (ifa = ifaddr; ifa != NULL; ifa = ifa->ifa_next) {
    if (ifa->ifa_addr == NULL)
      continue;

    family = ifa->ifa_addr->sa_family;
    
    if (strcmp(ifa->ifa_name, "lo") == 0 ||
        family != AF_INET && family != AF_INET6) {
      continue;
    }

    struct net_interface *node = create_node(list, ifa->ifa_name);
    if (node == NULL) {
      syslog(LOG_USER | LOG_INFO, "create_node() failed for %s", ifa->ifa_name);
      break;
    }

    handle_gni(node, node->ip_address, ifa->ifa_addr, family);
    
    if (ifa->ifa_netmask)
      handle_gni(node, node->netmask, ifa->ifa_netmask, family);    
    
    collect_tx_rx_stats(node->name, &node->tx_bytes, &node->rx_bytes);
  }
  freeifaddrs(ifaddr);
}

int free_list(struct net_interface **list){
  if (*list == NULL) {
    return 1;
  }
  struct net_interface *to_delete = *list;
  while (*list != NULL) {
    *list = (*(list))->next;
    free(to_delete);
    to_delete = *list;
  }
  return 0;
}