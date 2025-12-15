#include <argp.h>
#include "../include/argument.h"

static struct argp_option options[] = {
    {"device_id", 'i', "DEVICE_ID", 0, "Device ID"},
    {"device_secret", 's', "DEVICE_SECRET", 0, "Device Secret"},
    {"product_id", 'p', "PRODUCT_ID", 0, "Product ID"},
    {"daemon", 'd', 0, 0, "Run program as a daemon {default: false}"},
    {0}};

static error_t parse_opt(int key, char *arg, struct argp_state *state) {
  arguments *arguments = state->input;
  switch (key) {
  case 'i':
    arguments->device_id = arg;
    break;
  case 's':
    arguments->device_secret = arg;
    break;
  case 'p':
    arguments->product_id = arg;
    break;
  case 'd':
    arguments->daemon = true;
    break;
  case ARGP_KEY_END:
    if (!arguments->device_id || !arguments->device_secret ||
        !arguments->product_id) {
      argp_usage(state);
    }
    break;
  default:
    return ARGP_ERR_UNKNOWN;
  }
  return 0;
}

static char doc[] =
    "Log Program - a program that periodically logs current system devices "
    "information and sends it to Tuya virtual device";

static struct argp argp = {options, parse_opt, "", doc};

int handle_args(int argc, char **argv, unsigned int flag, int *restr,
                arguments *args) {
  for (int i = 1; i < argc; i++) {
    if (argv[i] == NULL || argv[i][0] == '\0') {
      printf("Incorrect usage: arguments cannot be empty!\n");
      return -1;
    }
  }
  int ret = argp_parse(&argp, argc, argv, flag, restr, args);
  return ret;
}