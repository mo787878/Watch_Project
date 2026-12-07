#include "ui.h"
#include "PageManager.h"

void ui_init(void)
{
    Pages_Init();
}

void ui_destroy(void)
{
    Pages_Destroy();
}