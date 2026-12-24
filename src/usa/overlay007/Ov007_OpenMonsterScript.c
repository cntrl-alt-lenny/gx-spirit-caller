#include "../game/ov007_core.h"

extern const u32 data_020f7920[];

int Ov007_OpenMonsterScript(EffectView *view) {
    view->card = func_02021174(data_020f7920);
    func_02021428(view->card);
    func_02022228(0, (int)view->cardPath);
    return 1;
}
