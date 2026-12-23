#include "../game/ov017_core.h"

/* Last step: saves what the player wears now and frees everything. */
int Ov017_FinishCloset(void) {
    Ov017_FreeMenuSprites(&gOv017_Menu);
    Ov017_SavePlayer(&gOv017_Player);
    func_02005c44(ENGINE_SUB);
    func_02005c44(ENGINE_MAIN);
    func_02001b84();
    func_0202c158();
    func_0202aeec();
    func_020068fc();
    return 1;
}
