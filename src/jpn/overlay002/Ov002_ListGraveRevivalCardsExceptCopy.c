#include "../game/ov002_effect_choices.h"
#include "../game/card_text.h"
#include "../game/ov002_summon_rules.h"

/* List the monsters in the player's own grave that can be summoned, except one copy. */
void Ov002_ListGraveRevivalCardsExceptCopy(int player, int unusedCard, int exceptCopy) {
    int side = player & 1;
    u32 graveIndex;
    Ov002CardWord *card;

    graveIndex = 0;
    if (DUEL.players[side].graveCount <= graveIndex) {
        return;
    }
    card = DUEL.players[side].grave;
    do {
        if (Card_IsMonster(card->id) != 0 &&
                Ov002_CanSpecialSummonFromGrave(player, player, graveIndex) != 0) {
            if (exceptCopy != COPY_AT(card)) {
                Ov002_AddToCardList(player, GRAVE, graveIndex);
            }
        }
        graveIndex++;
        card++;
    } while (graveIndex < DUEL.players[side].graveCount);
}
