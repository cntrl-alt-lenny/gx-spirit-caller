#include "../game/ov002_effect_steps.h"
#include "../game/card_text.h"
#include "../game/ov002_summon_rules.h"

extern int Card_HasSameName(int first, int second);

void Ov002_ListCardsForSameNameDeckSummon(int player, int unusedEffectId, int filter) {
    unsigned int i = 0;
    unsigned int side = player & 1;
    int id;
    Ov002CardWord *p;

    if (DUEL.players[side].deckCount <= i) {
        return;
    }
    p = DUEL.players[side].deck;
    do {
        id = p->id;
        if (Card_IsMonster(id) != 0 && Card_HasSameName(id, filter) != 0 &&
                Ov002_CanSpecialSummonCard(player, id) != 0) {
            if (Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, PARASITE_PARACIDE, p->index * 2 +
                    p->player) == 0) {
                Ov002_AddToCardList(player, DECK, i);
            }
        }
        i++;
        p++;
    } while (i < DUEL.players[side].deckCount);
}
