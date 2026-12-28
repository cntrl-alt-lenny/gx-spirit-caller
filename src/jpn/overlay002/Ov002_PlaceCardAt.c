#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern void Ov002_ClearEffectsReferringToCopy(Ov002CardWord *card);
extern void Ov002_ClearCopyKindThreeEffects(int copy);
extern void Ov002_InitMonsterSlot(int player, int slot, const Ov002CardWord *card, int value,
        int active);
extern void Ov002_InitSpellOrTrapSlot(int player, int slot, const Ov002CardWord *card, int faceUp);
extern void Ov002_PutOnTopOfDeck(int player, const Ov002CardWord *card);
extern void Ov002_PutOnBottomOfDeck(int player, const Ov002CardWord *card);
extern void Ov002_AddToExtraDeck(int player, const Ov002CardWord *card);
extern void Ov002_AddToGrave(const Ov002CardWord *card);
extern void Ov002_AddToRemoved(const Ov002CardWord *card, int value);
extern int Ov002_AddToHand(int player, const Ov002CardWord *card);

/* For slots, value packs face-up state below battle position. For the Deck,
 * a non-zero value selects the bottom. Removed cards keep the value. */
void Ov002_PlaceCardAt(int player, int area, int value, Ov002CardWord *card) {
    switch (area) {
    case EXTRA_DECK:
        Ov002_AddToExtraDeck(player, card);
        break;
    case DECK:
        if (value != 0) {
            Ov002_PutOnBottomOfDeck(player, card);
        } else {
            Ov002_PutOnTopOfDeck(player, card);
        }
        break;
    case GRAVE:
        Ov002_AddToGrave(card);
        break;
    case REMOVED:
        Ov002_AddToRemoved(card, value);
        break;
    case HAND:
        Ov002_AddToHand(player, card);
        break;
    case 16:
        break;
    default:
        if (area < MONSTER_SLOTS) {
            Ov002_InitMonsterSlot(player, area, card, ((unsigned short)value >> 8) & 0xff,
                    value & 0xff);
        } else {
            Ov002_InitSpellOrTrapSlot(player, area, card, value & 0xff);
        }
        break;
    }
    if (area != HAND && area != EXTRA_DECK && area != DECK) {
        return;
    }
    Ov002_ClearEffectsReferringToCopy(card);
    Ov002_ClearCopyKindThreeEffects(card->index * 2 + card->player);
}
