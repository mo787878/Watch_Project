#include "user_HardwareInitTask.h"

#include "cmsis_os.h"
#include "delay.h"
#include "CST816.h"
#include "lvgl.h"
#include "lv_port_disp.h"
#include "lv_port_indev.h"
#include "ui_test.h"

#include <stdio.h>

static uint16_t dma_test_buf[32 * 32];

void HardwareInitTask(void *argument)
{
    (void)argument;
    delay_init();

    printf("Hardware init start\r\n");

    lv_init();

    lv_port_disp_init();
    printf("LVGL display init done\r\n");

    lv_port_indev_init();
    CST816_Config_AutoSleepTime(5);
    printf("LVGL touch init done\r\n");

    ui_test_init();
    printf("LVGL test UI created\r\n");
    
    vTaskDelete(NULL);
}