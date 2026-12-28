#include "../game/ov002_effect_choices.h"

enum { ATTR_EARTH = 5 };

extern int Card_IsMonster(int id);
extern u32 Card_GetLevel(int id);
extern int Ov002_CardHasAttribute(int a, int b);
/* Can the player Special Summon this card from the grave? */
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);

/* List the Earth monsters up to Level 4 in the own grave that can be summoned, except one copy. */
void Ov002_ListCardsForSpiritualEarthArtKurogane(int player, int unusedCard, int exceptCopy) {
    u32 graveIndex = 0;
    int id;
    Ov002CardWord *card;

    if (DUEL.players[player & 1].graveCount <= graveIndex) {
        return;
    }
    card = DUEL.players[player & 1].grave;
    do {
        id = card->id;
        if (Card_IsMonster(id) != 0 && (int)Card_GetLevel(id) <= 4 &&
                Ov002_CardHasAttribute(id, ATTR_EARTH) != 0 && exceptCopy != COPY_AT(card) &&
                Ov002_CanSpecialSummonFromGrave(player, player, graveIndex) != 0) {
            Ov002_AddToCardList(player, GRAVE, graveIndex);
        }
        graveIndex++;
        card++;
    } while (graveIndex < DUEL.players[player & 1].graveCount);
}
