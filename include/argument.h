#ifndef ARGUMENT_H
#define ARGUMENT_H
#include <stdbool.h>
typedef struct{
  char *device_id;
  char *device_secret;
  char *product_id;
  bool daemon;
}arguments;
int handle_args(int argc, char **argv, unsigned int flag, int *restr, arguments *args);
#endif