#include "../game/ov003_core.h"

extern void Scene_SetFunction(int (*scene)(void));      /* goes to a scene */
extern int Duel_RunScene(void);                     /* the duel, with all that belongs to it */

/* Frees everything and goes on to the duel. */
int Ov003_FinishJanken(void) {
    volatile u32 *display = &REG_DISPCNT;

    *display &= ~PLANES_MASK;
    REG_DB_DISPCNT &= ~PLANES_MASK;
    Ov003_FreeSprites(&gOv003_Janken);
    SpriteList_Free(ENGINE_MAIN);
    SpriteList_Free(ENGINE_SUB);
    Text_FreeFonts();
    GameText_Free();
    CardData_Free();
    Memory_FreeGroups();
    GX_SetGraphicsMode(1, 0, 1);
    GXS_SetGraphicsMode(0);
    {
        volatile u32 *scroll = &REG_BG1OFS;
        volatile u32 *subScroll = &REG_DB_BG0OFS;

        scroll[0] = 0;
        scroll[1] = 0;
        scroll[2] = 0;
        subScroll[0] = 0;
        subScroll[1] = 0;
        subScroll[2] = 0;
        subScroll[3] = 0;
        /* REG_BLDCNT */
        func_0208e2f4((volatile u16 *)((char *)subScroll - 0xfc0), 0x3f, -16);
    }
    func_0208e2f4(&REG_DB_BLDCNT, 0x3f, -16);
    gSharedState.firstPlayer = gSharedState.player ^ gOv003_SceneState.order;
    Scene_SetFunction(Duel_RunScene);
    return 1;
}
