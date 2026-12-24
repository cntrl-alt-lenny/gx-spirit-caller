#include "ov004_wifi.h"

extern const u16 gOv004_NamedMessageBox[];
/* Where the name goes in each language: x and y. */
extern const u16 gOv004_NamePositions[][2];
extern const u16 gOv004_NameTops[][2];

/* Shows a text on the lower screen, with a name in it. */
void Ov004_ShowMessageWithName(u16 *name, int message) {
    UiCanvas *canvas = Ov004_CreateDisplayCanvas(UI_BOTTOM, UI_FONT_M);
    u16 *text = Ov004_GetMessage(gOv004_Messages, message);

    Ov004_DrawTextInBox(canvas, gOv004_NamedMessageBox[0], gOv004_NamedMessageBox[1],
                        gOv004_NamedMessageBox[2], gOv004_NamedMessageBox[3], UI_TEXT_COLOR,
                        Ov004_GetTextFlags(), text);
    Ov004_DrawText(canvas, gOv004_NamePositions[Ov004_GetLanguage()][0],
                   gOv004_NameTops[Ov004_GetLanguage()][0], UI_TEXT_COLOR, UI_TEXT_AT_POINT, name);
    Ov004_MarkCanvasDirty(canvas);
}
