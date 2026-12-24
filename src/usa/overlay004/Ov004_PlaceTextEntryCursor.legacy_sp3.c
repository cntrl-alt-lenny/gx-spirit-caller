#include "ov004_wifi.h"

extern u8 gOv004_TextEntryColumns[];
extern u8 gOv004_TextEntryRows[];

void Ov004_PlaceTextEntryCursor(void) {
    int sel = gOv004_TextEntry->length;
    int col = sel & 0xf;
    int row = sel >> 4;

    if ((u32)sel >= 0x20) {
        col = 0xf;
        row = 1;
    }
    UiOam_SetPosition(gOv004_TextEntry->cursor, gOv004_TextEntryColumns[col],
                      gOv004_TextEntryRows[row]);
}
