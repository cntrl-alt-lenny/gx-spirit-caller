#include "game/ov019_core.h"

/* Last step: hides every layer and frees everything. */
int Ov019_FinishDuelistList(void) {
    REG_DISPCNT &= ~PLANES_MASK;
    REG_DB_DISPCNT &= ~PLANES_MASK;
    Ov019_FreeListSprites(&gOv019_List);
    Ov019_FreePortraits(&gOv019_Info);
    func_02005c60(ENGINE_MAIN);
    func_02005c60(ENGINE_SUB);
    func_02001ba4();
    func_0202c1ac();
    func_0202af40();
    func_02006918();
    return 1;
}
