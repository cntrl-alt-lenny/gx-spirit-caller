#include "ov004_wifi.h"

typedef struct {
    UiPoint pos;
    UiPoint size;
} Area;

extern UiPoint gOv004_AddressEntryCellSize;
extern Area gOv004_AddressEntryCellArea;
extern u8 gOv004_AddressEntryColumns[];

void Ov004_DrawAddressEntry(void) {
    Area area = gOv004_AddressEntryCellArea;
    u16 text[2];
    int i;

    area.size = gOv004_AddressEntryCellSize;
    Ov004_ClearCanvas(gOv004_AddressEntry->canvas, 0);
    text[1] = 0;
    for (i = 0; i < 12; i++) {
        text[0] = gOv004_AddressEntry->digits[i];
        area.pos.x = gOv004_AddressEntryColumns[i];
        Ov004_DrawTextInBox(gOv004_AddressEntry->canvas, area.pos.x, area.pos.y, area.size.x,
                            area.size.y, UI_TEXT_COLOR, UI_TEXT_CENTRED, text);
    }
    Ov004_MarkCanvasDirty(gOv004_AddressEntry->canvas);
}
