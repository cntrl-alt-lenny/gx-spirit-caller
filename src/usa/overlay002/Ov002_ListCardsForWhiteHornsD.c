#include "../game/ov002_player_fields.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_list_actions.h"

extern unsigned int Card_GetType(int id);

/* Lists the Spell Cards in the opponent's grave. */
void Ov002_ListCardsForWhiteHornsD(int player, int unusedEffectId, int unusedFilter) {
    u32 i = 0;
    Ov002CardWord *card;
    Ov002Player *record;
    int opponent = 1 - player;

    if (gOv002_Duel_GraveCount[opponent & 1].value > i) {
        record = &DUEL.players[opponent & 1];
        card = record->grave;
        do {
            if (Card_GetType(card->id) == CARD_TYPE_SPELL) {
                Ov002_AddToCardList(opponent, GRAVE, i);
            }
            i++;
            card++;
        } while (i < record->graveCount);
    }
}
