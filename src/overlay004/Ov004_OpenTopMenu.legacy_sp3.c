#include "ov004_wifi.h"

/* The members by their own symbols: check_references.py refuses base + offset. */
extern const UiRectColumn gOv004_TopMenuCursorLeft[];
extern const UiRectColumn gOv004_TopMenuCursorTop[];
extern const UiRectColumn gOv004_TopMenuCursorRight[];
extern const UiRectColumn gOv004_TopMenuCursorBottom[];
extern u8 gOv004_TopMenuChoice;

void Ov004_OpenTopMenu(void) {
    Ov004_LoadTopMenu();
    Ov004_ShowTitle(UI_TITLE_WIFI);
    Ov004_OpenTopMessage(MSG_TOP_MENU, -1, 0);
    Ov004_ShowTopPicture(4);
    Ov004_ShowCursor(gOv004_TopMenuCursorLeft[gOv004_TopMenuChoice][0],
                     gOv004_TopMenuCursorRight[gOv004_TopMenuChoice][0],
                     gOv004_TopMenuCursorTop[gOv004_TopMenuChoice][0],
                     gOv004_TopMenuCursorBottom[gOv004_TopMenuChoice][0]);
    Ov004_SetScreen(Ov004_FadeInTopMenu);
}
