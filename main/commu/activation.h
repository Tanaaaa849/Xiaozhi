#ifndef __ACTIVATE_H__
#define __ACTIVATE_H__

#include "Com_Debug.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/event_groups.h"

typedef struct
{
    bool is_activated;  // 是否已经激活的标志

    char *device_id;
    char *client_id;

    char *ws_url;
    char *token;
    char *code;
} activation_data_t;
extern activation_data_t activation_data;

void activation_check(void);

#endif
