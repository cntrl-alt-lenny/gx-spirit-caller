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

void Ov002_PlaceCardAt(int arg0, int kind, int v, Ov002CardWord *p) {
    switch (kind) {
    case EXTRA_DECK:
        Ov002_AddToExtraDeck(arg0, p);
        break;
    case DECK:
        if (v != 0)
            Ov002_PutOnBottomOfDeck(arg0, p);
        else
            Ov002_PutOnTopOfDeck(arg0, p);
        break;
    case GRAVE:
        Ov002_AddToGrave(p);
        break;
    case REMOVED:
        Ov002_AddToRemoved(p, v);
        break;
    case HAND:
        Ov002_AddToHand(arg0, p);
        break;
    case 16:
        break;
    default:
        if (kind < 5)
            Ov002_InitMonsterSlot(arg0, kind, p, ((unsigned short)v >> 8) & 0xff, v & 0xff);
        else
            Ov002_InitSpellOrTrapSlot(arg0, kind, p, v & 0xff);
        break;
    }
    if (kind != HAND && kind != EXTRA_DECK && kind != DECK)
        return;
    Ov002_ClearEffectsReferringToCopy(p);
    Ov002_ClearCopyKindThreeEffects(p->index * 2 + p->player);
}
