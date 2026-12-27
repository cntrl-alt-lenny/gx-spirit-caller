#include "../game/ov002_ai.h"

extern int Card_IsEffectMonster(int id);
extern int Card_GetFlipKind(int id);

int Ov002_AiShouldRevealSetMonsters(Ov002Effect *effect) {
    int i, j;
    int count = 0;

    for (i = 0; i < 2; i++) {
        Ov002Slot *slot = DUEL.players[i & 1].slots;
        for (j = 0; j < 5; j++, slot++) {
            if (slot->card.id != 0) {
                if (Card_IsEffectMonster(slot->card.id) != 0) {
                    count++;
                }
            }
        }
    }
    if (DUEL.players[(1 - effect->player) & 1].lifePoints <= count * 500) {
        return 1;
    }
    {
        count = 0;
        for (j = 0; j < 5; j++) {
            if (DUEL.players[(1 - effect->player) & 1].slots[j].card.id != 0 && DUEL.players[(1 -
                    effect->player) & 1].slots[j].faceUp == 0) {
                count++;
            }
            {
                if (DUEL.players[effect->player & 1].slots[j].card.id != 0 &&
                        DUEL.players[effect->player & 1].slots[j].faceUp == 0) {
                    if (Card_GetFlipKind(DUEL.players[effect->player & 1].slots[j].card.id) != 0) {
                        return 0;
                    }
                }
            }
        }
        if (count <= 0) {
            return 0;
        }
        return 1;
    }
}
