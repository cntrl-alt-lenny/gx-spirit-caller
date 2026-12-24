#include "ov004_wifi.h"

extern const char gOv004_PathJtNullNsc[];
extern const UiArea gOv004_TopMessageBox;

/* Shows a text on the upper screen. The character at `index`, unless it is negative, becomes
 * `digit`. Returns FALSE if one is there already. */
BOOL Ov004_OpenTopMessage(int message, int index, int digit) {
    UiCanvas *canvas;
    u16 *text;

    if (gOv004_TopMessageOpen) {
        return FALSE;
    }
    Ov004_LoadGraphics(gOv004_PathJtNullNsc, GXS_LoadBG0Scr);
    REG_DB_BG0OFS = SCROLL_X(0) | SCROLL_Y(-110);
    canvas = Ov004_CreateDisplayCanvas(UI_TOP, UI_FONT_M);
    text = Ov004_GetMessageWithDigit(gOv004_Messages, message, index, digit);
    Ov004_DrawTextInBox(canvas, gOv004_TopMessageBox.x, gOv004_TopMessageBox.y,
                        gOv004_TopMessageBox.width, gOv004_TopMessageBox.height, UI_TEXT_COLOR,
                        Ov004_GetTextFlags(), text);
    Ov004_MarkCanvasDirty(canvas);
    gOv004_TopMessageOpen = TRUE;
    return TRUE;
}
