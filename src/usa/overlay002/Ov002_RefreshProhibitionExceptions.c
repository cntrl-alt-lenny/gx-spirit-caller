#include "../game/ov002_effects.h"
#include "game/card_ids.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_recheck.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_slot_stats.h"

extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effectKey,
        int kindAndParameter,
        unsigned short value);

void Ov002_RefreshProhibitionExceptions(int player, int slot) {
    int side, otherSlot, declaredId;
    Ov002Slot *entry;
    int copy;
    Ov002CardWord *deckCard;
    Ov002Player *row;
    int deckIndex, deckPlayer;

    if (SLOT(player, slot).card.id != PROHIBITION) {
        return;
    }
    declaredId = SLOT(player, slot).counter;
    Ov002_QueueRemoveSlotEffect(player, slot, PROHIBITION, 1);
    for (side = 0; side < 2; side++) {
        entry = DUEL.players[side & 1].slots;
        for (otherSlot = 0; otherSlot <= FIELD_SLOT; otherSlot++) {
            if (Ov002_SlotMatchesCardName(side, otherSlot, declaredId) != 0) {
                Ov002_QueueAddSlotEffect(player, slot, PROHIBITION, 3, (u16)(COPY(entry->card)));
            }
            entry++;
        }
    }
    if (declaredId != PARASITE_PARACIDE) {
        return;
    }
    for (deckPlayer = 0; deckPlayer < 2; deckPlayer++) {
        row = &DUEL.players[deckPlayer & 1];
        deckIndex = 0;
        if (deckIndex < row->deckCount) {
            deckCard = row->deck;
            do {
                copy = COPY_AT(deckCard);
                if (Ov002_SlotHasEffectValue(deckPlayer, PLAYER_EFFECTS, PARASITE_PARACIDE, copy) !=
                        0) {
                    Ov002_QueueAddSlotEffect(player, slot, PROHIBITION, 3, (u16)copy);
                }
                deckIndex++;
                deckCard++;
            } while (deckIndex < row->deckCount);
        }
    }
}
