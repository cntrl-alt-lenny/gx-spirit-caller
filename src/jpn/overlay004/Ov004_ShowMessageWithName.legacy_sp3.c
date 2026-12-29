#include "ov004_wifi.h"

/* Where the name goes in each language: x and y. */
const UiPoint gOv004_NamePositions[] = {
    { 107, 34 },
    { 108, 34 },
    { 124, 34 },
    { 93, 34 },
    { 95, 34 },
    { 125, 34 },
};

/* Shows a text on the lower screen, with a name in it. */
void Ov004_ShowMessageWithName(u16 *name, int message) {
    UiCanvas *canvas = Ov004_CreateDisplayCanvas(UI_BOTTOM, UI_FONT_M);
    u16 *text = Ov004_GetMessage(gOv004_Messages, message);

    Ov004_DrawTextInBox(canvas, gOv004_NamedMessageBox.x, gOv004_NamedMessageBox.y,
                        gOv004_NamedMessageBox.width, gOv004_NamedMessageBox.height, UI_TEXT_COLOR,
                        Ov004_GetTextFlags(), text);
    Ov004_DrawText(canvas, gOv004_NamePositions[Ov004_GetLanguage()].x,
                   gOv004_NamePositions[Ov004_GetLanguage()].y, UI_TEXT_COLOR, UI_TEXT_AT_POINT,
                   name);
    Ov004_MarkCanvasDirty(canvas);
}
