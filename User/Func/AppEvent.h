#ifndef APP_EVENT_H
#define APP_EVENT_H

#include "cmsis_os.h"

typedef enum
{
    APP_EVENT_NONE = 0,
    APP_EVENT_KEY_PRESSED
} app_event_t;

osStatus_t AppEvent_Init(void);
osStatus_t AppEvent_Send(const app_event_t *event);
osStatus_t AppEvent_Receive(
    app_event_t *event,
    uint32_t timeout);

#endif