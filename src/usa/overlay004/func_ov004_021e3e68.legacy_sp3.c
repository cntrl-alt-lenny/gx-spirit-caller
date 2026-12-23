#include "ov004_wifi.h"

extern const u8 data_ov004_02208d9c[][4];
extern const UiPoint data_ov004_02208d98;

static inline void SetPosition(UiOam *oam, int x, int y) {
    oam->attr01 = (oam->attr01 & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
}

static inline void SetPriority(UiOam *oam, int priority) {
    oam->attr2 = (oam->attr2 & ~0xc00) | (priority << 10);
}

void func_ov004_021e3e68(int type) {
    if (data_ov004_022938b8 != 0) {
        return;
    }
    data_ov004_022938b8 = func_ov004_021ff740(0xc, 4);
    data_ov004_022938b8->type = type;
    data_ov004_022938b8->oam = func_ov004_021fe590(0, data_ov004_02208d9c[type][0]);
    SetPosition(data_ov004_022938b8->oam, data_ov004_02208d98.x, data_ov004_02208d98.y);
    SetPriority(data_ov004_022938b8->oam, 2);
    data_ov004_022938b8->task = func_ov004_02200900(0, func_ov004_021e3d4c, 0, 0x78);
}
