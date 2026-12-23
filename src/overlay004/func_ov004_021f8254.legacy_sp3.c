#include "ov004_wifi.h"

void func_ov004_021f8254(int index) {
    StoredProfile *page = &data_ov004_02293c30->pages[index];
    func_020945f4(page, 0, 0xef);
    page->data.status = 0xff;
    func_ov004_021f8034(index);
}
