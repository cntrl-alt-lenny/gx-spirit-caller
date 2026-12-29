#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "../game/card_text.h"
#include "../game/ov002_summon_materials.h"

extern int Card_IsToken(int id);
extern int Card_CanSpecialSummonByEffect(int id);

/* Field selection filter: a face-up monster, not a token, of the answering player that an effect may
 * Special Summon. area + index is its slot. */
int Ov002_FilterInfernoRecklessSummonMonster(int player, int area, int index) {
    int slot = area + index;
    u32 id;

    if (player != TURN.requestPlayer) {
        return 0;
    }
    if (slot > LAST_MONSTER_SLOT) {
        return 0;
    }
    id = DUEL.players[player & 1].slots[slot].card.id;
    if (id == 0) {
        return 0;
    }
    if (DUEL.players[player & 1].slots[slot].faceUp == 0) {
        return 0;
    }
    if (Card_IsMonster(id) == 0) {
        return 0;
    }
    if (Card_IsToken(id) != 0) {
        return 0;
    }
    return (Card_CanSpecialSummonByEffect(id) != 0) ? PICK_TARGET_MASK : 0;
}
