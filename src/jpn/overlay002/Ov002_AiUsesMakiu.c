#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern int Ov002_GetSlotDefense(int player, int slot);

/* Yes with a face-up Summoned Skull and a face-up opposing monster of at most 2500 DEF. */
int Ov002_AiUsesMakiu(Ov002Effect *effect) {
    int slot;
    int slotOffset;

    if (Ov002_CountFaceUpCardsOf(effect->player, SUMMONED_SKULL) == 0) {
        return 0;
    }
    for (slot = 0, slotOffset = 0; slot < MONSTER_SLOTS; slot++,
            slotOffset += sizeof(Ov002Slot)) {
        char *row = (char *)&DUEL + ((1 - effect->player) & 1) * (int)sizeof(Ov002Player);
        Ov002Slot *monster = (Ov002Slot *)(row + slotOffset + 0x30);
        int id = monster->card.id;
        int faceUp;
        if (id == 0) {
            continue;
        }
        faceUp = monster->faceUp;
        if (faceUp == 0) {
            continue;
        }
        if (Ov002_GetSlotDefense(1 - effect->player, slot) <= 2500) {
            return 1;
        }
    }
    return 0;
}
