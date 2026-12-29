#include "../game/ov017_core.h"

/* Last step: saves what the player wears now and frees everything. */
int Ov017_FinishCloset(void) {
    Ov017_FreeMenuSprites(&gOv017_Menu);
    Ov017_SaveLooksAndFreePlayerGraphics(&gOv017_Player);
    SpriteList_Free(ENGINE_SUB);
    SpriteList_Free(ENGINE_MAIN);
    Text_FreeFonts();
    GameText_Free();
    CardData_Free();
    Memory_FreeGroups();
    return 1;
}
