#include "PageManager.h"

#include "Screens/HomePage/ui_HomePage.h"
#include "Screens/MenuPage/ui_MenuPage.h"
#include "Screens/SettingsPage/ui_SettingsPage.h"
#include "Screens/TimeSetPage/ui_TimeSetPage.h"
#include "Screens/DateSetPage/ui_DateSetPage.h"
#include "Screens/AboutPage/ui_AboutPage.h"
#include "Screens/CalendarPage/ui_CalendarPage.h"
#include "Screens/TimerPage/ui_TimerPage.h"
#include "Screens/CalculatorPage/ui_CalculatorPage.h"
#include "Screens/Game2048Page/ui_Game2048Page.h"

#define PAGE_STACK_MAX_DEPTH 4U

const page_t Page_Home = {
    .name = "Home",
    .init = ui_HomePage_init,
    .deinit = ui_HomePage_deinit,
};

const page_t Page_Menu = {
    .name = "Menu",
    .init = ui_MenuPage_init,
    .deinit = ui_MenuPage_deinit,
};

const page_t Page_Settings = {
    .name = "Settings",
    .init = ui_SettingsPage_init,
    .deinit = ui_SettingsPage_deinit,
};

const page_t Page_TimeSet = {
    .name = "TimeSet",
    .init = ui_TimeSetPage_init,
    .deinit = ui_TimeSetPage_deinit,
};

const page_t Page_DateSet = {
    .name = "DateSet",
    .init = ui_DateSetPage_init,
    .deinit = ui_DateSetPage_deinit,
};

const page_t Page_About = {
    .name = "About",
    .init = ui_AboutPage_init,
    .deinit = ui_AboutPage_deinit,
};

const page_t Page_Calendar = {
    .name = "Calendar",
    .init = ui_CalendarPage_init,
    .deinit = ui_CalendarPage_deinit,
};

const page_t Page_Timer = {
    .name = "Timer",
    .init = ui_TimerPage_init,
    .deinit = ui_TimerPage_deinit,
};

#include "Screens/CalculatorPage/ui_CalculatorPage.h"

const page_t Page_Calculator = {
    .name = "Calculator",
    .init = ui_CalculatorPage_init,
    .deinit = ui_CalculatorPage_deinit,
};

const page_t Page_Game2048 = {
    .name = "Game2048",
    .init = ui_Game2048Page_init,
    .deinit = ui_Game2048Page_deinit,
};

static const page_t *page_stack[PAGE_STACK_MAX_DEPTH];
static uint8_t page_stack_top = 0;

static const page_t *Page_Get_Current_Internal(void)
{
    if (page_stack_top == 0)
    {
        return NULL;
    }

    return page_stack[page_stack_top - 1];
}

void Page_Load(const page_t *page)
{
    const page_t *current_page;
    uint8_t next_top;

    if (page == NULL)
    {
        return;
    }

    current_page = Page_Get_Current_Internal();

    if (current_page == page)
    {
        return;
    }

    if (page_stack_top >= PAGE_STACK_MAX_DEPTH)
    {
        return;
    }

    if (current_page != NULL &&
        current_page->deinit != NULL)
    {
        current_page->deinit();
    }

    next_top = page_stack_top;
    page_stack[next_top] = page;
    page_stack_top = next_top + 1;

    if (page->init != NULL)
    {
        page->init();
    }
}

void Page_Back(void)
{
    const page_t *current_page;

    if (page_stack_top == 0)
    {
        Page_Load(&Page_Home);
        return;
    }

    if (page_stack_top == 1)
    {
        return;
    }

    current_page = page_stack[page_stack_top - 1];

    if (current_page->deinit != NULL)
    {
        current_page->deinit();
    }

    page_stack_top--;

    current_page = page_stack[page_stack_top - 1];

    if (current_page->init != NULL)
    {
        current_page->init();
    }
}

void Pages_Init(void)
{
    page_stack_top = 0;
    Page_Load(&Page_Home);
}

void Pages_Destroy(void)
{
    const page_t *current_page;

    if (page_stack_top == 0)
    {
        return;
    }

    current_page = page_stack[page_stack_top - 1];

    if (current_page->deinit != NULL)
    {
        current_page->deinit();
    }

    page_stack_top = 0;
}

const page_t *Page_Get_Current(void)
{
    return Page_Get_Current_Internal();
}