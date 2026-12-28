#include "../game/ov002_effects.h"
#include "game/card_ids.h"

extern int Ov002_CountActiveMonstersIncludingBattle(int arg0);
extern void Ov002_QueueSetFieldSpell(int cardId);

int Ov002_RecheckFieldSpell(void) {
    int player;
    int leavingBit;
    int fieldSpell = 0;
    u32 leavingSlots = DUEL.leavingSlots;
    int id;

    int word;
    for (player = 0, leavingBit = FIELD_SLOT; player < 2; player++, leavingBit += 16) {

        word = *(int *)&SLOT(player, FIELD_SLOT).card;
        id = ((unsigned)(word << 19)) >> 19;
        if (id != 0 && SLOT(player, FIELD_SLOT).faceUp != 0 &&
                (((SLOT(player, FIELD_SLOT).flags >> 1) | (SLOT(player, FIELD_SLOT).flags >> 2)) &
                        1) == 0 &&
                (leavingSlots & (1 << leavingBit)) == 0) {
            fieldSpell = id;
        }
    }
    if (fieldSpell == 0) {
        if (Ov002_CountActiveMonstersIncludingBattle(MAIDEN_OF_THE_AQUA)) {
            fieldSpell = UMI;
        }
    }
    if (DUEL.fieldSpell == fieldSpell) {
        return 0;
    }
    Ov002_QueueSetFieldSpell(fieldSpell);
    return 1;
}
