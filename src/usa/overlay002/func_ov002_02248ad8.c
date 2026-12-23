#include "../game/ov002_duel.h"

extern int func_0202df24(int id, int other);
extern void func_ov002_02253370(int player, int kind, int idx);
void func_ov002_02248ad8(int player, int id)
{
    u32 i;
    u32 side;
    Ov002CardWord *e;
    switch (id) {
    case 0x1293: id = 0x1291; break;
    case 0x1308: id = 0x12e5; break;
    case 0x139d: id = 0xfe4; break;
    case 0x1807: id = 0x180b; break;
    case 0x180b: id = 0x180c; break;
    case 0x180c: id = 0x1807; break;
    case 0x189f: id = 0x18a3; break;
    }
    i = 0;
    side = player & 1;
    if (i >= data_ov002_022cf08c.players[side].deckCount) return;
    e = data_ov002_022cf08c.players[side].deck;
    do {
        if (func_0202df24(e->id, id) != 0) {
            func_ov002_02253370(player, 13, i);
        }
        i++;
        e++;
    } while (i < data_ov002_022cf08c.players[side].deckCount);
}
