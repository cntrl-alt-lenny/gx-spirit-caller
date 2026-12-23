#include "ov004_wifi.h"

extern u8 data_ov004_02209884[];

void func_ov004_021f7350(int mode, UiRect *rect) {
    rect->left = data_ov004_02293c28->corner.x;
    rect->right = rect->left + 0xc;
    switch (mode) {
    case 0:
        break;
    case 1:
        rect->top = data_ov004_02293c28->corner.y + data_ov004_02293c28->position;
        rect->bottom = rect->top + data_ov004_02209884[data_ov004_02293c28->size];
        break;
    case 2:
        rect->top = data_ov004_02293c28->corner.y - 0xd;
        rect->bottom = data_ov004_02293c28->corner.y;
        break;
    case 3:
        rect->top = data_ov004_02293c28->corner.y + data_ov004_02293c28->length;
        rect->bottom = rect->top + 0xd;
        break;
    case 4:
        rect->top = data_ov004_02293c28->corner.y;
        rect->bottom = rect->top + data_ov004_02293c28->length;
        break;
    }
}
