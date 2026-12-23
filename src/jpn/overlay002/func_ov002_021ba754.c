/* func_ov002_021ba754: fill a player's main deck and extra deck from two lists of card numbers. */
#include "../game/ov002_duel.h"

struct Input { u32 deckCount, unk4, extraCount; u16 deck[95], extra[80]; };
void func_ov002_021ba754(int player, struct Input *in) {
    u32 i;
    u32 index = 1;
    data_ov002_022cf08c.players[player & 1].deckCount = 0;
    for (i = 0; i < in->deckCount; i++) {
        Ov002CardWord *card = &data_ov002_022cf08c.players[player & 1].deck[i];
        card->id = in->deck[i];
        card->player = player;
        card->index = index++;
        data_ov002_022cf08c.records[card->index * 2 + card->player].id = in->deck[i];
        data_ov002_022cf08c.players[player & 1].deckCount++;
    }
    data_ov002_022cf08c.players[player & 1].extraCount = 0;
    for (i = 0; i < in->extraCount; i++) {
        Ov002CardWord *card = &data_ov002_022cf08c.players[player & 1].extra[i];
        card->id = in->extra[i];
        card->player = player;
        card->index = index++;
        data_ov002_022cf08c.records[card->index * 2 + card->player].id = in->extra[i];
        data_ov002_022cf08c.players[player & 1].extraCount++;
    }
    data_ov002_022cf08c.players[player & 1].lastIndex = index - 1;
    data_ov002_022cf08c.players[player & 1].nextIndex = index;
}
