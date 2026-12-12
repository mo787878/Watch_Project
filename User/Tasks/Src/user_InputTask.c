#include "user_InputTask.h"

#include "cmsis_os.h"
#include "key.h"
#include "CST816.h"
#include "AppEvent.h"

#include <stdio.h>

void InputTask(void *argument)
{
    (void)argument;

    for (;;)
    {
        if (KeyScan(0) == 1)
        {
            app_event_t event = APP_EVENT_KEY_PRESSED;

            if (AppEvent_Send(&event) != osOK)
            {
                printf("Send key event failed\r\n");
            }
        }
        
       osDelay(10);
    }
}