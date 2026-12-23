#include "game/ov017_core.h"

/* Last step: saves what the player wears now and frees everything. */
int Ov017_FinishCloset(void) {
    Ov017_FreeMenuSprites(&gOv017_Menu);
    Ov017_SavePlayer(&gOv017_Player);
    func_02005c60(ENGINE_SUB);
    func_02005c60(ENGINE_MAIN);
    func_02001ba4();
    func_0202c1ac();
    func_0202af40();
    func_02006918();
    return 1;
}
