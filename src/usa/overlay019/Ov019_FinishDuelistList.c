#include "../game/ov019_core.h"

/* Last step: hides every layer and frees everything. */
int Ov019_FinishDuelistList(void) {
    REG_DISPCNT &= ~PLANES_MASK;
    REG_DB_DISPCNT &= ~PLANES_MASK;
    Ov019_FreeListSprites(&gOv019_List);
    Ov019_FreePortraits(&gOv019_Info);
    SpriteList_Free(ENGINE_MAIN);
    SpriteList_Free(ENGINE_SUB);
    Text_FreeFonts();
    GameText_Free();
    CardData_Free();
    Memory_FreeGroups();
    return 1;
}
