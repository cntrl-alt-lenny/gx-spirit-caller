#include "../game/ov002_effect_choices.h"
#include "../game/ov002_fusion_rules.h"
#include "../game/ov002_summon_rules.h"

/* List the Fusion Monsters that the player can make from cards in the hand or on the field. */
void Ov002_ListCardsForHandOrFieldFusion(int player, int unusedCard, int unusedFilter) {
    int side = player & 1;
    u32 extraIndex;
    Ov002CardWord *card;

    extraIndex = 0;
    if (DUEL.players[side].extraCount <= extraIndex) {
        return;
    }
    card = DUEL.players[side].extra;
    do {
        int id = card->id;

        if (Ov002_CanFuseFromHandOrField(player, id) != 0 &&
                Ov002_IsSummonTypeAndAttributeAllowed(player, id) != 0) {
            Ov002_AddToCardList(player, EXTRA_DECK, extraIndex);
        }
        extraIndex++;
        card++;
    } while (extraIndex < DUEL.players[side].extraCount);
}
