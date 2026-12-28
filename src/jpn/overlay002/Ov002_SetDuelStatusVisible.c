#include "../game/ov002_view.h"
#include "../game/scene2d.h"
#include <nitro/gx.h>

extern int Vram_ResetBgBanks(void);
extern int Vram_ResetObjBanks(void);
extern void Layer_SetSpriteMapping(int layer, int mapping);
extern void Ov002_LoadDuelStatusSprites(Ov002DuelStatus *);
extern void Ov002_LoadDuelistPortrait(Ov002DuelStatus *self, int side, int expression);
extern void Ov002_UpdateTurnPlayerStub(Ov002DuelStatus *display, int unused);
extern void Ov002_LoadStatusPhase(Ov002DuelStatus *self, int phase);
extern void Ov002_LoadResultBanner(void *self, int result, int flag);

enum { STATUS_LAYERS = 0x1e, SPRITE_LAYER = 0x10 };
#define REG_DISPCNT (*(volatile unsigned int *)0x04000000)

void Ov002_SetDuelStatusVisible(Ov002DuelStatus *status, int visible) {
    unsigned int planes;

    status->visible = visible;
    status->promptHidden = gKeys.held == 0;
    if (status->enabled == 0) {
        return;
    }
    if (visible) {
        planes = (REG_DISPCNT & 0x1f00) >> 8;
        REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | ((planes & ~STATUS_LAYERS) << 8);
        Vram_ResetBgBanks();
        Vram_ResetObjBanks();
        GX_SetBankForOBJ(0x60);
        REG_DISPCNT = (REG_DISPCNT & 0xffcfffef) | 0x10;
        Layer_SetSpriteMapping(4, 0);
        Ov002_LoadDuelStatusSprites(status);
        Ov002_LoadDuelistPortrait(status, 0, status->expressions[0]);
        Ov002_LoadDuelistPortrait(status, 1, status->expressions[1]);
        Ov002_UpdateTurnPlayerStub(status, status->turnPlayer);
        Ov002_LoadStatusPhase(status, status->phase);
        if (status->resultBanner) {
            Ov002_LoadResultBanner(status, gSharedState.duelResult, 1);
        }
        planes = (REG_DISPCNT & 0x1f00) >> 8;
        REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | ((planes | SPRITE_LAYER) << 8);
    } else {
        Vram_ResetBgBanks();
        Vram_ResetObjBanks();
        planes = (REG_DISPCNT & 0x1f00) >> 8;
        REG_DISPCNT = (REG_DISPCNT & ~0x1f00) | ((planes & ~STATUS_LAYERS) << 8);
        REG_DISPCNT &= ~0xe000;
        *(volatile unsigned short *)0x04000050 = 0;
    }
}
