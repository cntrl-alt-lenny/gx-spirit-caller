#include "../game/ov002_status.h"
#include <nnsys/g2d.h>

extern int Link_GetKind(void);
extern int Link_GetSignalStrength(void);
extern unsigned char gOv002_DuelSpriteOamManager[];
extern void Ov002_DrawLifePointChange(Ov002StatusPanel *self, int side);
extern void Ov002_DrawBattleValues(Ov002StatusPanel *status, int side);
extern void Ov002_DrawLifePoints(Ov002StatusPanel *self, int side);
extern void Ov002_DrawResultBanner(Ov002StatusPanel *status);
extern void Ov002_DrawPortraitsAndTurn(Ov002StatusPanel *status);
extern void Ov002_DrawPhaseAndMatchStatus(Ov002StatusPanel *status);

void Ov002_DrawDuelStatus(Ov002StatusPanel *self) {
    Ov002StatusSprite sprite;
    int i;

    if (self->enabled == 0) {
        return;
    }
    for (i = 0; i < 2; i++) {
        Ov002_DrawLifePointChange(self, i);
        Ov002_DrawBattleValues(self, i);
    }
    if (Link_GetKind() != 0) {
        int tile = (0x4380 + (Link_GetSignalStrength() << 8)) / 32;
        sprite.attr = 0x40ef2001;
        sprite.tile = tile;
        NNS_G2dEntryOamManagerOam(gOv002_DuelSpriteOamManager, &sprite, 1);
    }
    if (self->slide == 0) {
        return;
    }
    Ov002_DrawResultBanner(self);
    Ov002_DrawPortraitsAndTurn(self);
    for (i = 0; i < 2; i++) {
        Ov002_DrawLifePoints(self, i);
    }
    Ov002_DrawPhaseAndMatchStatus(self);
}
