#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"

extern char gOv002_Duel_GraveCount[];
extern unsigned int Card_GetType(int id);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

/* Lists the Spells in the opponent's Graveyard. */
void Ov002_ListCardsForGraverobber(int player, int unusedEffectId, int unusedFilter) {
    unsigned int i;
    Ov002CardWord *card;
    Ov002Player *row;
    int opponent = 1 - player;
    i = 0;
    if (*(unsigned int *)(gOv002_Duel_GraveCount + PLAYER_OFFSET(opponent)) > i) {
        row = (Ov002Player *)((char *)&DUEL + PLAYER_OFFSET(opponent));
        card = row->grave;
        do {
            if (Card_GetType(card->id) == CARD_TYPE_SPELL) {
                Ov002_AddToCardList(opponent, GRAVE, i);
            }
            i++;
            card++;
        } while (i < row->graveCount);
    }
}
