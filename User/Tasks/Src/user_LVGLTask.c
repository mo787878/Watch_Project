#include "user_LVGLTask.h"

#include "cmsis_os.h"
#include "lvgl.h"

void LvHandlerTask(void *argument)
{
    (void)argument;

    for (;;)
    {
        lv_timer_handler();
        osDelay(5);
    }
}