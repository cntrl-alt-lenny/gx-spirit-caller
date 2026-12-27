#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern int Card_IsMonster(int id);
extern int func_ov002_021ca360(int arg0, int arg1);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForLastTurn(int player, int unused1, int unused2) {
    unsigned int i = 0;

    int id;
    Ov002CardWord *row;
    if (data_ov002_022cf08c.players[player & 1].deckCount <= i) return;
    row = data_ov002_022cf08c.players[player & 1].deck;
    do {
        id = row->id;
        if (Card_IsMonster(id) != 0 && func_ov002_021ca360(player, id) != 0) {
            if (Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, 0x12a1, row->index * 2 +
                    row->player) == 0) {
                Ov002_AddToCardList(player, DECK, i);
            }
        }
        i++;
        row++;
    } while (i < data_ov002_022cf08c.players[player & 1].deckCount);
}
