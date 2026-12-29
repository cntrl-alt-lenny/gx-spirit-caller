#include "ov004_wifi.h"

void Ov004_EraseSlot(int index) {
    StoredProfile *page = &gOv004_Settings->pages[index];
    MI_CpuFill8(page, 0, 0xef);
    page->data.status = 0xff;
    Ov004_WriteSettingsPageAndSlotFlags(index);
}
