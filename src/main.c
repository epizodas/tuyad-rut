#include "tuyalink_core.h"

#include <stdlib.h>
#include <string.h>
#include <syslog.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>
#include <stdbool.h>
#include <stdio.h>
#include "./include/argument.h"
#include "./include/util.h"
#include "./include/tuya.h"

volatile sig_atomic_t stop = 0;

static void handle_signal(int sig) {
  (void)sig;
  syslog(LOG_USER | LOG_INFO, "stopping");
  stop = 1;
}

static void sig_handler(void) {
  struct sigaction sa;
  sa.sa_handler = handle_signal;
  sigemptyset(&sa.sa_mask);
  sa.sa_flags = 0;
  for (int i = 1; i < NSIG; i++) {
    if (i == SIGINT || i == SIGQUIT || i == SIGTERM || i == SIGHUP)
      sigaction(i, &sa, NULL);
    else
      signal(i, SIG_IGN);
  }
}

int main(int argc, char *argv[])
{
  sig_handler();

  arguments args;
  memset(&args, 0, sizeof(arguments));

  if (handle_args(argc, argv, 0, 0, &args) != 0){
    return EXIT_FAILURE;
  }

  const char *LOGNAME = "TUYAD_LOG";
  openlog(LOGNAME, LOG_PID, LOG_USER);
  syslog(LOG_USER | LOG_INFO, "started");

  tuya_mqtt_context_t *client = init_tuya(args.device_id, args.device_secret); 
  if (!client){
    return EXIT_FAILURE;
  }

  while (!stop) {
    static time_t last_report = 0;
    time_t now = time(NULL);

    if (now - last_report >= 60) {
      last_report = now;
      collect_and_send(client);
    }
    tuya_mqtt_loop(client);
    usleep(10000);
  }
  free_client(client);
  free(client);
  return 0;
}