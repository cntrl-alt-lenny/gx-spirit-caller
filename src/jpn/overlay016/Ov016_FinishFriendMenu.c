#include "../game/ov016_core.h"

/* Last step: hides every layer and frees everything. */
int Ov016_FinishFriendMenu(void) {
    REG_DISPCNT &= ~PLANES_MASK;
    REG_DB_DISPCNT &= ~PLANES_MASK;
    Ov016_FreeMenu(&gOv016_Menu);
    func_02005c44(ENGINE_MAIN);
    func_02005c44(ENGINE_SUB);
    func_02001b84();
    func_0202c158();
    func_0202aeec();
    func_020068fc();
    return 1;
}
