#include "ov004_wifi.h"

extern u8 data_ov004_02209624[];

void func_ov004_021f70f0(int mode, UiRect *rect) {
    rect->left = data_ov004_022939c8->corner.x;
    rect->right = rect->left + 0xc;
    switch (mode) {
    case 0:
        break;
    case 1:
        rect->top = data_ov004_022939c8->corner.y + data_ov004_022939c8->position;
        rect->bottom = rect->top + data_ov004_02209624[data_ov004_022939c8->size];
        break;
    case 2:
        rect->top = data_ov004_022939c8->corner.y - 0xd;
        rect->bottom = data_ov004_022939c8->corner.y;
        break;
    case 3:
        rect->top = data_ov004_022939c8->corner.y + data_ov004_022939c8->length;
        rect->bottom = rect->top + 0xd;
        break;
    case 4:
        rect->top = data_ov004_022939c8->corner.y;
        rect->bottom = rect->top + data_ov004_022939c8->length;
        break;
    }
}
