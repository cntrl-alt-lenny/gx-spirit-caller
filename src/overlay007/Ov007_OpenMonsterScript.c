#include "game/ov007_core.h"

extern const u32 data_020f7a00[];

int Ov007_OpenMonsterScript(EffectView *view) {
    view->card = func_020211c8(data_020f7a00);
    func_0202147c(view->card);
    func_0202227c(0, (int)view->cardPath);
    return 1;
}
