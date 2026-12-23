#include "ov004_wifi.h"

void func_ov004_021f7ff4(int index) {
    StoredProfile *page = &data_ov004_022939d0->pages[index];
    MI_CpuFill8(page, 0, 0xef);
    page->data.status = 0xff;
    func_ov004_021f7dd4(index);
}
