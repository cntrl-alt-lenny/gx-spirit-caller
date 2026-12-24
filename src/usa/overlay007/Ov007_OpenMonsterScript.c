#include "../game/ov007_core.h"

extern const u32 data_020f7920[];

int Ov007_OpenMonsterScript(EffectView *view) {
    view->card = Script_Open(data_020f7920);
    Script_Start(view->card);
    Script_SetPath(0, (int)view->cardPath);
    return 1;
}
