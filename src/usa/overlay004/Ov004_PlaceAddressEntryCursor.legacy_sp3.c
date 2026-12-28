#include "ov004_wifi.h"

extern const u8 gOv004_AddressEntryColumns[];

void Ov004_PlaceAddressEntryCursor(void) {
    DigitScreen *work = gOv004_AddressEntry;
    int i = (int)work->position > 3 ? 3 : (int)work->position;

    UiOam_SetPosition(work->cursor, gOv004_AddressEntryColumns[i * 3 + 2], 0x28);
}
