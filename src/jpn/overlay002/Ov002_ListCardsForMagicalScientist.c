#include "../game/ov002_effect_choices.h"
#include "../game/ov002_summon_rules.h"

extern u32 Card_GetLevel(int id);
/* Both return 0 for fixed lists of ids. The first also refuses Spirit monsters. */
extern int Card_CanSpecialSummonByEffect(int id);
extern int Card_AllowsFusionSummon(int id);

/* List the cards of Level 6 or lower in the Fusion Deck that these checks let through:
 * special summon by an effect, Fusion Summon, and the type and attribute rules of the field. */
void Ov002_ListCardsForMagicalScientist(int player, int unusedCard, int unusedFilter) {
    u32 i;
    int side = player & 1;
    Ov002CardWord *card;

    i = 0;
    if (DUEL.players[side].extraCount <= i) {
        return;
    }
    card = DUEL.players[side].extra;
    do {
        int id = card->id;

        if ((int)Card_GetLevel(id) <= 6 && Card_CanSpecialSummonByEffect(id) && Card_AllowsFusionSummon(id) &&
                Ov002_IsSummonTypeAndAttributeAllowed(player, id)) {
            Ov002_AddToCardList(player, EXTRA_DECK, i);
        }
        i++;
        card++;
    } while (i < DUEL.players[side].extraCount);
}
