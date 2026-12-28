#include "ov004_wifi.h"

/* The members by their own symbols: check_references.py refuses base + offset. */
extern const UiRectColumn gOv004_OptionsMenuCursorRects[];
extern const UiRectColumn gOv004_OptionsMenuCursorTop[];
extern const UiRectColumn gOv004_OptionsMenuCursorRight[];
extern const UiRectColumn gOv004_OptionsMenuCursorBottom[];
extern u8 gOv004_OptionsMenuChoice;

void Ov004_MoveOptionsMenuCursor(int dir) {
    if (dir == 1) {
        gOv004_OptionsMenuChoice = FX_ModS32(gOv004_OptionsMenuChoice + 2, 3);
    } else {
        gOv004_OptionsMenuChoice = FX_ModS32(gOv004_OptionsMenuChoice + 1, 3);
    }
    Ov004_PlaySound(UI_SOUND_CURSOR);
    Ov004_ShowCursor(gOv004_OptionsMenuCursorRects[gOv004_OptionsMenuChoice][0],
                     gOv004_OptionsMenuCursorRight[gOv004_OptionsMenuChoice][0],
                     gOv004_OptionsMenuCursorTop[gOv004_OptionsMenuChoice][0],
                     gOv004_OptionsMenuCursorBottom[gOv004_OptionsMenuChoice][0]);
}
