#include "game/card_ids.h"
#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"
#include "../game/card_text.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_summon_rules.h"

extern unsigned int Card_GetType(int id);
extern int Card_GetDefenceOrUnknown(int id);

void Ov002_ListCardsForPyramidTurtle(int player, int card, int unused2) {
    int side = player & 1;
    unsigned i = 0;
    int id;
    Ov002CardWord *p;
    if (gOv002_Duel.players[side].deckCount > i) {
        p = gOv002_Duel.players[side].deck;
        do {
            id = p->id;
            if (Card_IsMonster(id) != 0 && Card_GetDefenceOrUnknown(id) <= 0x7d0 &&
                Card_GetType(id) == Card_GetType(card) &&
                Ov002_CanSpecialSummonCard(player, id) != 0) {
                if (Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, PARASITE_PARACIDE,
                                             p->index * 2 + p->player) == 0) {
                    Ov002_AddToCardList(player, DECK, i);
                }
            }
            i++;
            p++;
        } while (i < gOv002_Duel.players[side].deckCount);
    }
}
