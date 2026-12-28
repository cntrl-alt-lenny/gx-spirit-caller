#include "ov004_wifi.h"

extern u8 gOv004_OptionsMenuChoice;
extern u8 gOv004_OptionsMenuChosen;
extern UiOam *gOv004_OptionsMenuPicture;
extern UiPoint gOv004_OptionsMenuPicturePosition;
/* The members by their own symbols: check_references.py refuses base + offset. */
extern const UiRectColumn gOv004_OptionsMenuCursorRects[];
extern const UiRectColumn gOv004_OptionsMenuCursorTop[];
extern const UiRectColumn gOv004_OptionsMenuCursorRight[];
extern const UiRectColumn gOv004_OptionsMenuCursorBottom[];

void Ov004_OpenOptionsMenu(void) {
    gOv004_OptionsMenuChosen = 0;
    Ov004_LoadOptionsMenu();
    Ov004_ShowTitle(UI_TITLE_OPTIONS);
    Ov004_ShowTopPicture(3);
    Ov004_OpenTopMessage(MSG_OPTIONS_MENU, -1, 0);
    gOv004_OptionsMenuPicture = Ov004_CreateCellEntry(UI_BOTTOM, 0x5b);
    UiOam_SetPosition(gOv004_OptionsMenuPicture, gOv004_OptionsMenuPicturePosition.x,
                      gOv004_OptionsMenuPicturePosition.y);
    gOv004_OptionsMenuPicture->priority = 3;
    Ov004_ShowCursor(gOv004_OptionsMenuCursorRects[gOv004_OptionsMenuChoice][0],
                     gOv004_OptionsMenuCursorRight[gOv004_OptionsMenuChoice][0],
                     gOv004_OptionsMenuCursorTop[gOv004_OptionsMenuChoice][0],
                     gOv004_OptionsMenuCursorBottom[gOv004_OptionsMenuChoice][0]);
    Ov004_SetScreen(Ov004_FadeInOptionsMenu);
}
