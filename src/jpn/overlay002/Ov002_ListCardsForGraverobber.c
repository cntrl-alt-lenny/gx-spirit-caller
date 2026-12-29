#include "../game/ov002_player_fields.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_list_actions.h"

extern unsigned int Card_GetType(int id);

/* Lists the Spells in the opponent's Graveyard. */
void Ov002_ListCardsForGraverobber(int player, int unusedEffectId, int unusedFilter) {
    unsigned int i;
    Ov002CardWord *card;
    Ov002Player *row;
    int opponent = 1 - player;
    i = 0;
    /* Keep the byte offsets for graveCount to match the indexed loads. */
    if (*(unsigned int *)((char *)gOv002_Duel_GraveCount + PLAYER_OFFSET(opponent)) > i) {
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
