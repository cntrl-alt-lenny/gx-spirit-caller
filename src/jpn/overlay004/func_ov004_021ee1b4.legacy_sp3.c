#include "ov004_wifi.h"

extern u8 data_ov004_022092fc[];
extern u8 data_ov004_022092e4[];
extern u16 data_ov004_022092e8[];

void func_ov004_021ee1b4(void) {
    UiRect rect = {0, 0, 0, 0};
    u16 str[2];
    int col;
    int i;
    u8 y2;
    u8 c;

    rect.top = data_ov004_022092e4[0];
    rect.right = data_ov004_022092e8[0];
    rect.bottom = data_ov004_022092e8[1];
    func_ov004_021fec14(data_ov004_02293958->canvas, 0);
    i = 0;
    y2 = data_ov004_022092e4[1];
    col = i;
    str[1] = 0;
    for (; i < 0x20; i++, col++) {
        if (i == 0x10) {
            col = 0;
            rect.top = y2;
        }
        c = data_ov004_02293958->text[i];
        if (c == 0x20) {
            str[0] = 0xe01d;
        } else {
            str[0] = c;
        }
        rect.left = data_ov004_022092fc[col];
        func_ov004_021fec2c(data_ov004_02293958->canvas, rect.left, rect.top, rect.right, rect.bottom, 2, 0x480, str);
    }
    func_ov004_021feb4c(data_ov004_02293958->canvas);
}
