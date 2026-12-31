#include "game/card_ids.h"
#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_slot_effects.h"

extern unsigned int Card_GetType(int id);
extern int Card_GetAttackOrUnknown(int id);
void Ov002_ListCardsForSameTypeSearchUpTo1500Atk(int a, int b, int unused2) {
    int player = a & 1;
    u32 i = 0;
    int id;
    Ov002CardWord *p;
    Ov002Player *base;
    if (i < gOv002_Duel.players[player].deckCount) {
        base = &gOv002_Duel.players[(u32)player];
        p = base->deck;
        do {
            id = p->id;
            if (Card_GetType(id) == Card_GetType(b) && Card_GetAttackOrUnknown(id) <= 0x5dc) {
                if (Ov002_SlotHasEffectValue(a, PLAYER_EFFECTS, PARASITE_PARACIDE,
                                             p->index * 2 + p->player) == 0) {
                    Ov002_AddToCardList(a, DECK, i);
                }
            }
            i++;
            p++;
        } while (i < base->deckCount);
    }
}
