#include "ov004_wifi.h"

extern u8 gOv004_TextEntryColumns[];
extern u8 gOv004_TextEntryRows[];
extern u16 gOv004_TextEntryCellSize[];

void Ov004_DrawTextEntry(void) {
    UiArea area = {0, 0, 0, 0};
    u16 str[2];
    int col;
    int i;
    u8 y2;
    u8 c;

    area.y = gOv004_TextEntryRows[0];
    area.width = gOv004_TextEntryCellSize[0];
    area.height = gOv004_TextEntryCellSize[1];
    Ov004_ClearCanvas(gOv004_TextEntry->canvas, 0);
    i = 0;
    y2 = gOv004_TextEntryRows[1];
    col = i;
    str[1] = 0;
    for (; i < 0x20; i++, col++) {
        if (i == 0x10) {
            col = 0;
            area.y = y2;
        }
        c = gOv004_TextEntry->text[i];
        if (c == 0x20) {
            str[0] = 0xe01d;
        } else {
            str[0] = c;
        }
        area.x = gOv004_TextEntryColumns[col];
        Ov004_DrawTextInBox(gOv004_TextEntry->canvas, area.x, area.y, area.width, area.height,
                            UI_TEXT_COLOR, UI_TEXT_CENTRED, str);
    }
    Ov004_MarkCanvasDirty(gOv004_TextEntry->canvas);
}
