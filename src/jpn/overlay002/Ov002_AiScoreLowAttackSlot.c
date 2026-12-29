#include "../game/ov002_ai.h"
#include "../game/ov002_prediction.h"

extern int Card_GetAttack(int id);

int Ov002_AiScoreLowAttackSlot(int player, int slotIndex) {
    Ov002CardWord *slot;
    unsigned id;
    int attack;

    slot = &DUEL.players[player & 1].slots[slotIndex].card;
    id = slot->id;
    if (id == 0x17de) {
        return 20000;
    }
    attack = Card_GetAttack(id);
    return 10000 - attack;
}
