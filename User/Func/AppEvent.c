#include "AppEvent.h"

#include <stddef.h>

#define APP_EVENT_QUEUE_LENGTH 8U

static osMessageQueueId_t appEventQueue = NULL;

osStatus_t AppEvent_Init(void)
{
    if (appEventQueue != NULL)
    {
        return osOK;
    }

    appEventQueue = osMessageQueueNew(
        APP_EVENT_QUEUE_LENGTH,
        sizeof(app_event_t),
        NULL);

    if (appEventQueue == NULL)
    {
        return osErrorResource;
    }

    return osOK;
}

osStatus_t AppEvent_Send(const app_event_t *event)
{
    if (event == NULL || appEventQueue == NULL)
    {
        return osErrorParameter;
    }

    return osMessageQueuePut(
        appEventQueue,
        event,
        0,
        0);
}

osStatus_t AppEvent_Receive(
    app_event_t *event,
    uint32_t timeout)
{
    if (event == NULL || appEventQueue == NULL)
    {
        return osErrorParameter;
    }

    return osMessageQueueGet(
        appEventQueue,
        event,
        NULL,
        timeout);
}