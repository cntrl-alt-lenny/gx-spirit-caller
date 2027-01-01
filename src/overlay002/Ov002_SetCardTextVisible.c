#include "game/hw_registers.h"
#include "game/ov002_view.h"
#include <nitro/g3.h>
#include <nitro/gx.h>
#include "game/card_text.h"

#include "game/script_player.h"

extern int Vram_ResetBgBanks(void);

void Ov002_SetCardTextVisible(Ov002CardText *view, int visible) {
    if (visible != 0) {
        Vram_ResetBgBanks();
        GX_SetBankForBG(0x60);
        GX_SetGraphicsMode(1, 0, 1);
        G3X_InitMtxStack();

        REG_DISP3DCNT &= 0xffffcffd;
        REG_DISP3DCNT = (REG_DISP3DCNT & ~0x3000) | 0x10;
        G3X_SetClearColor(0, 0x1f, 0x7fff, 0x3f, 0);

        REG_VIEWPORT = 0xbfff0000;
        REG_MTX_STORE = 0;

        REG_BG2CNT &= ~0x3;
        REG_BG2CNT =
            (REG_BG2CNT & 0x43) | 0xe00;
        REG_BG3CNT &= ~0x3;
        REG_BG3CNT =
            (REG_BG3CNT & 0x43) | 0xf00;

        if (view->script == 0) {
            view->script = Script_Open(gCardTextViewScript.words);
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
