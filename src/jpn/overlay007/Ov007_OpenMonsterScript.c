#include "../game/ov007_core.h"
#include "../game/script_lists.h"

int Ov007_OpenMonsterScript(EffectView *view) {
    view->card = Script_Open(gMonsterViewScript.words);
    Script_Start(view->card);
    Script_SetPath(0, view->cardPath);
    return 1;
}
