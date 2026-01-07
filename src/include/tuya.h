#ifndef TUYA_H
#define TUYA_H
tuya_mqtt_context_t *init_tuya(char *device_id, char *device_secret);
void free_client(tuya_mqtt_context_t **client);
void send_data(tuya_mqtt_context_t *client, char *msg);
#endif