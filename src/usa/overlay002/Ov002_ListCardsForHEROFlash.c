#include "../game/ov002_effect_choices.h"
#include "../game/ov002_field.h"
#include "../game/card_data.h"
#include "../game/card_text.h"
#include "../game/ov002_summon_rules.h"

#define FRAME_NORMAL 0

extern int Card_IsElementalHero(int id);

/* Lists the Normal Elemental HERO monsters in the deck that can be Special Summoned. */
void Ov002_ListCardsForHEROFlash(int player, int unusedCard, int unusedArg) {
    u32 i;

    for (i = 0; i < DUEL.players[player & 1].deckCount; i++) {
        u32 id = DUEL.players[player & 1].deck[i].id;

        if (Card_IsMonster(id) != 0 && Card_GetFrame(id) == FRAME_NORMAL &&
                Card_IsElementalHero(id) != 0 && Ov002_CanSpecialSummonCard(player, id) != 0) {
            Ov002_AddToCardList(player, DECK, i);
        }
    }
}
