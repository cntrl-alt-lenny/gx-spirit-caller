#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetLevel(int id);
extern int func_ov002_021ca360(int arg0, int arg1);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
void Ov002_ListCardsForInsectImitation(int player, int unused, int cardArg) {
    unsigned card = cardArg;

    unsigned target;
    int idx;
    int id;
    Ov002Player *base;
    int side = player & 1;

    Ov002CardWord *row;
    idx = 0;
    if (data_ov002_022cf08c.players[side].deckCount <= idx) return;
    {

        row = data_ov002_022cf08c.players[side].deck;
        base = &data_ov002_022cf08c.players[side];


        do {

            id = row->id;
            if (Card_GetType(id) == 10 && (target = card + 1) == Card_GetLevel(id) && func_ov002_021ca360(player, id) != 0) {
                if (Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, 0x12a1, row->index * 2 +
                        row->player) == 0) {
                    Ov002_AddToCardList(player, DECK, idx);
                }
            }
            idx++;
            row++;
        } while (idx < base->deckCount);
    }
}
