#include "../game/ov003_core.h"

extern void func_020057c0(int (*scene)(void));      /* goes to a scene */
extern int func_020125e8(void);                     /* the duel, with all that belongs to it */

/* Frees everything and goes on to the duel. */
int Ov003_FinishJanken(void) {
    volatile u32 *display = &REG_DISPCNT;

    *display &= ~PLANES_MASK;
    REG_DB_DISPCNT &= ~PLANES_MASK;
    Ov003_FreeSprites(&gOv003_Janken);
    func_02005c44(ENGINE_MAIN);
    func_02005c44(ENGINE_SUB);
    func_02001b84();
    func_0202c158();
    func_0202aeec();
    func_020068fc();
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
    data_02103fcc.firstPlayer = data_02103fcc.player ^ gOv003_SceneState.order;
    func_020057c0(func_020125e8);
    return 1;
}
