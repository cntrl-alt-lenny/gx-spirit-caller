#include "../game/ov002_view.h"
#include <nitro/g3.h>
#include <nitro/gx.h>

extern char data_020ce2a0[];

extern int func_0208ce70(void);
extern void *Script_Open(void *script);
extern int Script_Start(int *script);
extern int Script_GetSharedValue(int index);
extern int Script_SetSharedValue(unsigned int index, unsigned int value);
extern int Script_Close(void *slot);
extern void CardText_SetVisible(int active);

#define REG_3D_CONTROL (*(volatile unsigned short *)0x04000060)
#define REG_BG2CNT (*(volatile unsigned short *)0x0400000c)
#define REG_BG3CNT (*(volatile unsigned short *)0x0400000e)

void Ov002_SetCardTextVisible(Ov002CardText *view, int visible) {
    if (visible != 0) {
        func_0208ce70();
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
            view->script = Script_Open(data_020ce2a0);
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
