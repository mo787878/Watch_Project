#include "user_LVGLTask.h"

#include "cmsis_os.h"
#include "lvgl.h"
#include "AppEvent.h"
#include "PageManager.h"

void LvHandlerTask(void *argument)
{
    app_event_t event;

    (void)argument;

    for (;;)
    {
        while (AppEvent_Receive(&event, 0) == osOK)
        {
            switch (event)
            {
            case APP_EVENT_KEY_PRESSED:
                Page_Back();
                break;

            default:
                break;
            }
        }

        lv_timer_handler();
        osDelay(5);
    }
}