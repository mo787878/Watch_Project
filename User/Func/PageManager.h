#ifndef PAGE_MANAGER_H
#define PAGE_MANAGER_H

#include "lvgl.h"

typedef struct
{
    const char *name;
    void (*init)(void);
    void (*deinit)(void);
} page_t;

extern const page_t Page_Home;
extern const page_t Page_Menu;
extern const page_t Page_Settings;
extern const page_t Page_TimeSet;
extern const page_t Page_DateSet;
extern const page_t Page_About;
extern const page_t Page_Calendar;
extern const page_t Page_Timer;
extern const page_t Page_Calculator;
extern const page_t Page_Game2048;

void Pages_Init(void);
void Pages_Destroy(void);

void Page_Load(const page_t *page);
void Page_Back(void);

const page_t *Page_Get_Current(void);

#endif