#include "../game/ov002_ai.h"

extern int Card_IsMonster(int id);
extern int Card_IsSpecialSummonOnly(int card);
extern int Ov002_GetHandCardLevel(int side, int copy);

int Ov002_AiUsesCard5564(Ov002Effect *effect) {
    unsigned i;

    if ((DUEL.players[effect->player & 1].slots[PLAYER_EFFECTS].flags >> 17) & 1) {
        return 0;
    }
    i = 0;
    if (i < DUEL.players[effect->player & 1].handCount) {
        do {
            int id = DUEL.players[effect->player & 1].hand[i].id;
            if (Card_IsMonster(id) != 0 && Card_IsSpecialSummonOnly(id) == 0) {
                Ov002CardWord *slot = &DUEL.players[effect->player & 1].hand[i];
                if (Ov002_GetHandCardLevel(effect->player, slot->index * 2 + slot->player) >= 5) {
                    return 1;
                }
            }
            i++;
        } while (i < DUEL.players[effect->player & 1].handCount);
    }
    return 0;
}
