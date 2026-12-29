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
    int offset = (opponent & 1) * (int)sizeof(Ov002Player);

    /* A separate graveCount base keeps the first load outside the grave walk. */
    if (*(u32 *)((char *)gOv002_Duel_GraveCount + offset) > i) {
        record = (Ov002Player *)((char *)&DUEL + offset);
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
