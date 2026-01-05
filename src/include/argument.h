#ifndef ARGUMENT_H
#define ARGUMENT_H
typedef struct{
  char *device_id;
  char *device_secret;
  char *product_id;
}arguments;
int handle_args(int argc, char **argv, unsigned int flag, int *restr, arguments *args);
#endif
