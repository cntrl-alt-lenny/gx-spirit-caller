#include "ov004_wifi.h"

extern u8 data_ov004_0220955c[];
extern u8 data_ov004_02209544[];
extern u16 data_ov004_02209548[];

void func_ov004_021ee414(void) {
    UiRect rect = {0, 0, 0, 0};
    u16 str[2];
    int col;
    int i;
    u8 y2;
    u8 c;

    rect.top = data_ov004_02209544[0];
    rect.right = data_ov004_02209548[0];
    rect.bottom = data_ov004_02209548[1];
    func_ov004_021fee74(data_ov004_02293bb8->canvas, 0);
    i = 0;
    y2 = data_ov004_02209544[1];
    col = i;
    str[1] = 0;
    for (; i < 0x20; i++, col++) {
        if (i == 0x10) {
            col = 0;
            rect.top = y2;
        }
        c = data_ov004_02293bb8->text[i];
        if (c == 0x20) {
            str[0] = 0xe01d;
        } else {
            str[0] = c;
        }
        rect.left = data_ov004_0220955c[col];
        func_ov004_021fee8c(data_ov004_02293bb8->canvas, rect.left, rect.top, rect.right, rect.bottom, 2, 0x480, str);
    }
    func_ov004_021fedac(data_ov004_02293bb8->canvas);
}
