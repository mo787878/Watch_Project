#include "PageManager.h"

#include "Screens/HomePage/ui_HomePage.h"
#include "Screens/MenuPage/ui_MenuPage.h"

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

static const page_t *current_page = NULL;

void Page_Load(const page_t *page)
{
    if (page == NULL)
    {
        return;
    }

    if (current_page == page)
    {
        return;
    }

    if (current_page != NULL &&
        current_page->deinit != NULL)
    {
        current_page->deinit();
    }

    current_page = page;

    if (current_page->init != NULL)
    {
        current_page->init();
    }
}

    void Page_Back(void)
    {
        if (current_page == NULL)
        {
            Page_Load(&Page_Home);
            return;
        }

        if (current_page == &Page_Home)
        {
            return;
        }

        Page_Load(&Page_Home);
    }

    void Pages_Init(void)
    {
        current_page = NULL;
        Page_Load(&Page_Home);
    }

    void Pages_Destroy(void)
    {
        if (current_page != NULL &&
            current_page->deinit != NULL)
        {
            current_page->deinit();
        }

        current_page = NULL;
    }

    const page_t *Page_Get_Current(void)
    {
        return current_page;
    }
