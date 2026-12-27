#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

extern unsigned int Card_GetLevel(int id);
extern int Card_IsMonster(int id);
extern int func_ov002_021ca360(int arg0, int arg1);
extern int Ov002_SlotHasEffectValue(int side, int slot, int effectId, int value);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);

void Ov002_ListCardsForRopeOfSpirit(int player, int unused1, int unused2)
{
    unsigned int i = 0;
    int id;
    Ov002CardWord *slot;
    if (data_ov002_022cf08c.players[player & 1].deckCount <= i) return;
    slot = data_ov002_022cf08c.players[player & 1].deck;
    do {
        id = slot->id;
        if (Card_IsMonster(id) != 0 && Card_GetLevel(id) == 4 && func_ov002_021ca360(player,
                id) != 0 && Ov002_SlotHasEffectValue(player, PLAYER_EFFECTS, 0x12a1, slot->index *
                2 + slot->player) == 0)
            Ov002_AddToCardList(player, DECK, i);
        i++;
        slot++;
    } while (i < data_ov002_022cf08c.players[player & 1].deckCount);
}
