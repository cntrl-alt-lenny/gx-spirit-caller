#include "../game/ov002_chain.h"

extern int gOv002_PlayerTypes[];

extern int Ov002_CanActivateWithAnyMonsterInHand(Ov002Effect *effect, Ov002Effect *unusedContext);
extern int Ov002_AskYesNo(int text);
extern void Ov002_RequestDiscard(s32 player, s32 count, s32 monstersOnly, s32 opposingEffect);
extern int Ov002_AiPrefersDiscard(int id, int mode, int includeOptional);

int Ov002_ResolveTheCheerfulCoffin(Ov002Effect *self, Ov002Effect *previous) {
    int player = self->player;
    unsigned i, count;
    if (self->effectNegated) {
        return 0;
    }
    switch (EFFECTS.resolveResult) {
    case 0x80:
        EFFECTS.targetIndex = 3;
        return 0x7d;
    case 0x7f:
        if (EFFECTS.targetIndex == 0) {
            return 0;
        }
        if (Ov002_CanActivateWithAnyMonsterInHand(self, previous) == 0) {
            return 0;
        }
        if (gOv002_PlayerTypes[player] == 1) {
            gOv002_Duel.dialogResult = 0;
            count = gOv002_Duel.players[player & 1].handCount;
            for (i=0; i < count; i++) {
                if (Ov002_AiPrefersDiscard(gOv002_Duel.players[player & 1].hand[i].id, 0, 0))
                    gOv002_Duel.dialogResult = 1;
                count = gOv002_Duel.players[player & 1].handCount;
            }
        } else {
            Ov002_AskYesNo(0x28);
        }
        return 0x7e;
    case 0x7e:
        return gOv002_Duel.dialogResult ? 0x7d : 0;
    case 0x7d:
        Ov002_RequestDiscard(player, 1, 1, 0);
        --EFFECTS.targetIndex;
        return 0x7f;
    }
    return 0;
}
