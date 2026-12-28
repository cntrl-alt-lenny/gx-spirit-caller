#include "../game/ov002_chain.h"

extern void Ov002_QueueSetSlotFlag(int player, int slot, int bit, int enabled);

/* Sets flag bit 5 of this card's slot, if the card is still there. */
int Ov002_ResolveSlateWarrior(Ov002Effect *effect) {
    char *record = (char *)&DUEL + (effect->player & 1) * (int)sizeof(Ov002Player);
    int slot = effect->slot;
    Ov002CardWord *card = (Ov002CardWord *)(record + 0x30 + slot * sizeof(Ov002Slot));

    if (effect->copy != card->index * 2 + card->player) {
        return 0;
    }
    Ov002_QueueSetSlotFlag(effect->player, slot, 5, 1);
    return 0;
}
