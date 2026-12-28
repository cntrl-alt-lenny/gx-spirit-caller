#include "../game/ov007_core.h"

extern const u32 gMonsterViewScript[];

int Ov007_OpenMonsterScript(EffectView *view) {
    view->card = Script_Open(gMonsterViewScript);
    Script_Start(view->card);
    Script_SetPath(0, view->cardPath);
    return 1;
}
