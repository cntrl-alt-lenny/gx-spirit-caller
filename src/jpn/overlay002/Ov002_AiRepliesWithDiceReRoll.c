#include "../game/ov002_ai.h"

extern unsigned short Ov002_GetTargetSlot(Ov002Effect *effect, int index);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Card_IsNormalMonster(int id);
extern int Card_IsArchfiend(int id);

int Ov002_AiRepliesWithDiceReRoll(Ov002Effect *effect, Ov002Effect *previous) {
    int i;

    if (previous == 0) {
        return 0;
    }
    for (i = 0; i < previous->targetCount; i++) {
        int target = Ov002_GetTargetSlot(previous, i);
        int player = target & 0xff;
        int slot = ((u16)target >> 8) & 0xff;
        if (player == effect->player && slot <= FIELD_SLOT) {
            int cardId = Ov002_GetSlotCardId(player, slot);
            if (Card_IsNormalMonster(cardId) == 0 && Card_IsArchfiend(cardId) != 0) {
                if ((DUEL.players[player & 1].slots[slot].faceUp & ~((DUEL.players[player &
                        1].slots[slot].flags >> 6) & 1)) & ~(((DUEL.players[player &
                        1].slots[slot].flags >> 1) | (DUEL.players[player & 1].slots[slot].flags >>
                        2)) & 1)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
