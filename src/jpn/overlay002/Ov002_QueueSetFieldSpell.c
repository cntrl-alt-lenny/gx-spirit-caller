#include "../game/ov002_chain.h"

enum { TORNADO_WALL = 0x13f7 };

extern void Ov002_QueueCommand(u16 command, u16 a, u16 b, u16 c);
extern int Ov002_IsFieldSpell(int cardId);
extern int Card_HasSameName(int first, int second);
extern int Ov002_DestroySlotByCardId(int player, int slot, int opposing, int cardId);

/* Sets the field spell. If that replaces Umi, it asks to destroy the face-up Tornado Walls whose
 * flag bit 6 (effect off) is clear. */
void Ov002_QueueSetFieldSpell(int cardId) {
    int player, slot, i;

    Ov002_QueueCommand(DUEL_CMD_SET_FIELD_SPELL, cardId, 1, 0);
    if (Ov002_IsFieldSpell(UMI) == 0) {
        return;
    }
    if (Card_HasSameName(cardId, UMI) != 0) {
        return;
    }
    for (i = 0; i < 2; i++) {
        player = DUEL.turnPlayer ^ i;
        for (slot = FIRST_BACK_ROW; slot <= FIELD_SLOT; slot++) {
            if (SLOT(player, slot).card.id == TORNADO_WALL && SLOT(player, slot).active != 0 &&
                    !((SLOT(player, slot).flags >> 6) & 1)) {
                Ov002_DestroySlotByCardId(player, slot, 0, 0);
            }
        }
    }
}
