#include "../game/ov002_duel.h"

typedef struct {
    u16 id;
    u16 side:1;
    u16 pos:5;
    u16 rest2:10;
    u16 pad4:6;
    u16 index:9;
    u16 rest4:1;
    u16 pad6;
    u16 extra;
} Card;

extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
int func_ov002_02211984(Card *card)
{
    u16 index = card->index;
    u16 side = card->side;
    u16 pos = card->pos;
    int extra = 0;

    if (index != data_ov002_022cf08c.players[side & 1].slots[pos].card.index * 2 + data_ov002_022cf08c.players[side & 1].slots[pos].card.player) return 0;
    if (data_ov002_022cf08c.players[side & 1].slots[pos].active == 0) return 0;
    if (card->id == 0x19a5) extra = card->extra;
    Ov002_QueueAddSlotEffect(side, pos, card->id, 2, extra);
    return 0;
}
