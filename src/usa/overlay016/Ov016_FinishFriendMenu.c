#include "../game/ov016_core.h"

/* Last step: hides every layer and frees everything. */
int Ov016_FinishFriendMenu(void) {
    REG_DISPCNT &= ~PLANES_MASK;
    REG_DB_DISPCNT &= ~PLANES_MASK;
    Ov016_FreeMenu(&gOv016_Menu);
    SpriteList_Free(ENGINE_MAIN);
    SpriteList_Free(ENGINE_SUB);
    Text_FreeFonts();
    GameText_Free();
    CardData_Free();
    Memory_FreeGroups();
    return 1;
}
