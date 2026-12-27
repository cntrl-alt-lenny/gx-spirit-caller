#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern int Ov002_GetSlotDefense(int, int);

int Ov002_AiUsesMakiu(Ov002Effect *effect) {
    int slot;
    int slotOffset;

    if (Ov002_CountFaceUpCardsOf(effect->player, SUMMONED_SKULL) == 0) {
        return 0;
    }
    for (slot = 0, slotOffset = 0; slot < 5; slot++, slotOffset += sizeof(Ov002Slot)) {
        char *row = (char *)&DUEL + ((1 - effect->player) & 1) * (int)sizeof(Ov002Player);
        char *slotBase = row + slotOffset + 0x30;
        int id = ((Ov002CardWord *)slotBase)->id;
        int faceUp;
        if (id == 0) {
            continue;
        }
        faceUp = *(unsigned short *)(slotBase + 8);
        if (faceUp == 0) {
            continue;
        }
        if (Ov002_GetSlotDefense(1 - effect->player, slot) <= 2500) {
            return 1;
        }
    }
    return 0;
}
