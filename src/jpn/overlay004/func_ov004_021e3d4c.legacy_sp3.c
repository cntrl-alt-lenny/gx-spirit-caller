#include "ov004_wifi.h"
#include <nitro/wm_state.h>

extern const u8 data_ov004_02208d9c[][4];
extern const UiPoint data_ov004_02208d98;

extern int WM_GetLinkLevel(void);

#define REG_IME (*(volatile u16 *)0x04000208)

static inline u16 DisableIrq(void) {
    u16 prev = REG_IME;
    REG_IME = 0;
    return prev;
}

static inline u16 RestoreIrq(u16 enable) {
    u16 prev = REG_IME;
    REG_IME = enable;
    return prev;
}

static inline void SetPosition(UiOam *oam, int x, int y) {
    oam->attr01 = (oam->attr01 & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
}

static inline void SetPriority(UiOam *oam, int priority) {
    oam->attr2 = (oam->attr2 & ~0xc00) | (priority << 10);
}

void func_ov004_021e3d4c(UiTask *task, void *arg) {
    int level = 0;
    u16 irq = DisableIrq();

    if (WM_GetAllowedChannel() != 0x8000) {
        level = WM_GetLinkLevel();
    }
    RestoreIrq(irq);

    func_ov004_021fe5c8(0, data_ov004_02208d9c[data_ov004_022938b8->type][level],
                        data_ov004_022938b8->oam);
    SetPosition(data_ov004_022938b8->oam, data_ov004_02208d98.x, data_ov004_02208d98.y);
    SetPriority(data_ov004_022938b8->oam, 2);
}
