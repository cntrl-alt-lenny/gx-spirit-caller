#include "../game/ov002_effect_steps.h"

extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);
extern int Card_HasSameName(int first, int second);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern char gOv002_HandCounts[];
extern char gOv002_Duel_DeckCount[];
extern char gOv002_Duel_GraveCount[];

/* Lists the copies of the monster that the effect's card summons: Deck, then Graveyard (unless
 * Necrovalley stops it) and hand. */
void Ov002_ListCardsForNamedDeckGraveOrHandSummon(int player, int effectId, int unusedFilter) {
    u32 i;
    int offset;
    int id;
    Ov002CardWord *card;
    Ov002Player *row;

    switch (effectId) {
    case 0x1610:
        id = BUSTER_BLADER;
        break;
    case SKILLED_DARK_MAGICIAN:
        id = DARK_MAGICIAN;
        break;
    case 0x167d:
        id = 0x167c;
        break;
    case DEDICATION_THROUGH_LIGHT_AND_DARKNESS:
        id = DARK_MAGICIAN_OF_CHAOS;
        break;
    case BONDING_H2O:
        id = WATER_DRAGON;
        break;
    case PHOTON_GENERATOR_UNIT:
        id = CYBER_LASER_DRAGON;
        break;
    }
    if (!Ov002_IsSummonTypeAndAttributeAllowed(player, id)) {
        return;
    }
    offset = (player & 1) * (int)sizeof(Ov002Player);
    i = 0;
    if (i < *(u32 *)(gOv002_Duel_DeckCount + offset)) {
        row = (Ov002Player *)((char *)&DUEL + offset);
        card = row->deck;
        do {
            if (Card_HasSameName(card->id, id)) {
                Ov002_AddToCardList(player, DECK, i);
            }
            i++;
            card++;
        } while (i < row->deckCount);
    }
    if (!Ov002_CountActiveCards(NECROVALLEY) || Ov002_CountActiveCardsOf(player, 0x158b, -1)) {
        Ov002CardWord *graveCard;
        Ov002Player *graveRow;
        i = 0;
        if (i < *(u32 *)(gOv002_Duel_GraveCount + offset)) {
            graveRow = (Ov002Player *)((char *)&DUEL + offset);
            graveCard = graveRow->grave;
            do {
                if (Card_HasSameName(graveCard->id, id)) {
                    Ov002_AddToCardList(player, GRAVE, i);
                }
                i++;
                graveCard++;
            } while (i < graveRow->graveCount);
        }
    }
    {
        Ov002CardWord *handCard;
        Ov002Player *handRow;
        i = 0;
        if (i < *(u32 *)(gOv002_HandCounts + offset)) {
            handRow = (Ov002Player *)((char *)&DUEL + offset);
            handCard = handRow->hand;
            do {
                if (Card_HasSameName(handCard->id, id)) {
                    Ov002_AddToCardList(player, HAND, i);
                }
                i++;
                handCard++;
            } while (i < handRow->handCount);
        }
    }
}
