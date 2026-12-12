#include "user_TasksInit.h"
#include "user_HardwareInitTask.h"
#include "user_InputTask.h"
#include "user_LVGLTask.h"
#include "AppEvent.h"
         

#include <stdio.h>

static osThreadId_t hardwareInitHandle;
static osThreadId_t inputHandle;
static osThreadId_t lvglHandle;

static const osThreadAttr_t hardwareInitAttr = {
    .name = "HardwareInit",
    .stack_size = 2048,
    .priority = (osPriority_t)osPriorityHigh,
};

static const osThreadAttr_t inputTaskAttr = {
    .name = "InputTask",
    .stack_size = 2048,
    .priority = (osPriority_t)osPriorityNormal,
};

static const osThreadAttr_t lvglTaskAttr = {
    .name = "LvHandler",
    .stack_size = 4096,
    .priority = (osPriority_t)osPriorityLow,
};


void User_Tasks_Init(void)
{
    if (AppEvent_Init() != osOK)
    {
        printf("AppEvent_Init failed\r\n");
    }
    
    hardwareInitHandle = osThreadNew(
        HardwareInitTask,
        NULL,
        &hardwareInitAttr);

        if(hardwareInitHandle == NULL)
        {
            printf("Create HardwareInitTask failed\r\n");
        }   

    inputHandle = osThreadNew(
        InputTask,
        NULL,
        &inputTaskAttr);

        if(inputHandle == NULL)
        {
            printf("Create InputTask failed\r\n");
        }

    lvglHandle = osThreadNew(
        LvHandlerTask,
        NULL,
        &lvglTaskAttr);

    if (lvglHandle == NULL)
        {
            printf("Create LvHandlerTask failed\r\n");
        }
}