#include "../game/ov002_prediction.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_FindFreeMonsterZone(int player);
extern int Ov002_GetSlotBaseAttack(int player, int slot);
extern void Ov002_ClearDuelBytes(void *dst, int size);

int Ov002_AiSimulateSummon(int player, int id, u16 position, int tributeCount, u16 *tributes) {
    int i;
    int tributeAttack = 0;
    int slot;

    for (i = 0; i < tributeCount; i++) {
        int pair = tributes[i];
        int side = pair & 0xff;
        int tributeSlot = (pair >> 8) & 0xff;
        tributeAttack += Ov002_GetSlotBaseAttack(side, tributeSlot);
        Ov002_ClearDuelBytes(&DUEL.players[side & 1].slots[tributeSlot], sizeof(Ov002Slot));
    }
    slot = Ov002_FindFreeMonsterZone(player);
    if (slot < 0) {
        return slot;
    }
    DUEL.players[player & 1].slots[slot].card.id = id;
    DUEL.players[player & 1].slots[slot].faceUp = 1;
    DUEL.players[player & 1].slots[slot].battlePosition = position;
    if (id != THE_WINGED_DRAGON_OF_RA && id != 0x1654) {
        if (id != 0x1688) {
            return slot;
        }
        tributeAttack *= 2;
    }
    DUEL.players[player & 1].slots[slot].counter = tributeAttack;
    return slot;
}
