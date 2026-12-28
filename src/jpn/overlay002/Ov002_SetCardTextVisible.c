#include "../game/ov002_view.h"
#include <nitro/g3.h>
#include <nitro/gx.h>

extern char gCardTextViewScript[];

extern int Vram_ResetBgBanks(void);
struct Script;
extern struct Script *Script_Open(void *script);
struct Script;
extern int Script_Start(struct Script *script);
extern int Script_GetSharedValue(int index);
extern int Script_SetSharedValue(unsigned int index, unsigned int value);
struct Script;
extern int Script_Close(struct Script *slot);
extern void CardText_SetVisible(int active);

#define REG_3D_CONTROL (*(volatile unsigned short *)0x04000060)
#define REG_BG2CNT (*(volatile unsigned short *)0x0400000c)
#define REG_BG3CNT (*(volatile unsigned short *)0x0400000e)

void Ov002_SetCardTextVisible(Ov002CardText *view, int visible) {
    if (visible != 0) {
        Vram_ResetBgBanks();
        GX_SetBankForBG(0x60);
        GX_SetGraphicsMode(1, 0, 1);
        G3X_InitMtxStack();

        REG_3D_CONTROL &= 0xffffcffd;
        REG_3D_CONTROL =
            (REG_3D_CONTROL & ~0x3000) | 0x10;
        G3X_SetClearColor(0, 0x1f, 0x7fff, 0x3f, 0);

        *(volatile unsigned int *)0x04000580 = 0xbfff0000;
        *(volatile unsigned int *)0x0400044c = 0;

        REG_BG2CNT &= ~0x3;
        REG_BG2CNT =
            (REG_BG2CNT & 0x43) | 0xe00;
        REG_BG3CNT &= ~0x3;
        REG_BG3CNT =
            (REG_BG3CNT & 0x43) | 0xf00;

        if (view->script == 0) {
            view->script = Script_Open(gCardTextViewScript);
        }

        Script_Start(view->script);
        {
            int flags = Script_GetSharedValue(0);
            Script_SetSharedValue(0, flags | 4);
        }
    } else {
        if (view->script != 0) {
            Script_Close(view->script);
            view->script = 0;
        }
        {
            int flags = Script_GetSharedValue(0);
            Script_SetSharedValue(0, flags & ~4);
        }
    }

    CardText_SetVisible(visible);
}
