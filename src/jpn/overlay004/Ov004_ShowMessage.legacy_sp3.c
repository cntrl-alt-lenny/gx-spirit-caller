#include "ov004_wifi.h"

extern const UiArea gOv004_MessageBox;

/* Shows a text on the lower screen. */
void Ov004_ShowMessage(int message) {
    UiCanvas *canvas;
    u16 *text;

    canvas = Ov004_CreateDisplayCanvas(UI_BOTTOM, UI_FONT_M);
    text = Ov004_GetMessage(gOv004_Messages, message);
    Ov004_DrawTextInBox(canvas, gOv004_MessageBox.x, gOv004_MessageBox.y, gOv004_MessageBox.width,
                        gOv004_MessageBox.height, UI_TEXT_COLOR, Ov004_GetTextFlags(), text);
    Ov004_MarkCanvasDirty(canvas);
}
