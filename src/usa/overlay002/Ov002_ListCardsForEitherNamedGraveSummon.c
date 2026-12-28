#include "../game/ov002_effect_steps.h"

extern int Card_HasSameName(int first, int second);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);

/* Cards in the player's graveyard with one of the two names that belong to the effect. */
void Ov002_ListCardsForEitherNamedGraveSummon(int player, int effectId, int unusedFilter) {
    u32 idOrSide = effectId;    /* one variable for both keeps the original registers */
    int ids[2];
    u32 i;
    int j;
    Ov002CardWord *card;
    char *owner;
    int id;

    switch (idOrSide) {
    case CHIMERA_THE_FLYING_MYTHICAL_BEAST:
        ids[0] = GAZELLE_THE_KING_OF_MYTHICAL_BEASTS;
        ids[1] = BERFOMET;
        break;
    case MIRACLE_RESTORING:
        ids[0] = DARK_MAGICIAN;
        ids[1] = BUSTER_BLADER;
        break;
    }
    i = 0;
    idOrSide = player & 1;
    if (i >= DUEL.players[idOrSide].graveCount) {
        return;
    }
    owner = (char *)&DUEL + idOrSide * (int)sizeof(Ov002Player);
    card = ((Ov002Player *)owner)->grave;
    do {
        for (j = 0; j < 2; j++) {
            id = ids[j];
            if (Card_HasSameName(card->id, id) != 0 &&
                    Ov002_IsSummonTypeAndAttributeAllowed(player, id) != 0) {
                Ov002_AddToCardList(player, GRAVE, i);
                break;
            }
        }
        i++;
        card++;
    } while (i < ((Ov002Player *)owner)->graveCount);
}
