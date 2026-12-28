#include "../game/ov002_chain.h"

extern unsigned int Card_GetLevel(int id);
extern int Card_IsMonster(int id);
extern int Ov002_GoesToGrave(int copy);
extern int Ov002_DealEffectDamage(Ov002Effect *effect, int side, int amount);
extern void Ov002_RequestRandomDiscard(int player, int opposingEffect, int count);

int Ov002_ResolveThestalosTheFirestormMonarch(Ov002Effect *card) {
    switch (EFFECTS.resolveResult) {
    case 0x80: {
            int side = 1 - card->player;
            if (gOv002_Duel.players[side & 1].handCount == 0) {
                return 0;
            }
            Ov002_RequestRandomDiscard(side, 1, 1);
            return 0x7f;
        }
    case 0x7f:
        if (Ov002_GoesToGrave(gOv002_Duel.replyValues[0]) != 0) {
            int id = gOv002_Duel.records[gOv002_Duel.replyValues[0]].id;
            if (Card_IsMonster(id) != 0) {
                Ov002_DealEffectDamage(card, 1 - card->player, Card_GetLevel(id) * 100);
            }
        }
        return 0;
    default:
        return 0;
    }
}
