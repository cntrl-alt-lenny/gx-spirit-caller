#include "../game/ov002_duel.h"

struct Card { u32 id:13; u32 rest:19; };
struct Player { char pad[0xf8]; struct Card card; u32 unknown; unsigned short hp; unsigned short pad2; u32 pad3; u32 bits; char tail[0x75c]; };


extern int Ov002_CountActiveMonstersIncludingBattle(int arg0);
extern void Ov002_QueueSetFieldSpell(int id);
int func_ov002_02253710(void) {
    int i;
    int shift;
    int result = 0;
    u32 flags = data_ov002_022cf08c.leavingSlots;
    int id;
    struct Player *p;
    int card;
    for (i = 0, shift = 10; i < 2; i++, shift += 16) {


        card = *(int *)&data_ov002_022cf08c.players[i & 1].slots[10].card;
        id = ((unsigned)(card << 19)) >> 19;
        if (id != 0 && data_ov002_022cf08c.players[i & 1].slots[10].active != 0 &&
            (((data_ov002_022cf08c.players[i & 1].slots[10].flags >> 1) | (data_ov002_022cf08c.players[i & 1].slots[10].flags >> 2)) & 1) == 0 &&
            (flags & (1 << shift)) == 0) {
            result = id;
        }
    }
    if (result == 0) {
        if (Ov002_CountActiveMonstersIncludingBattle(0x13a2)) result = 0x10f4;
    }
    if (data_ov002_022cf08c.fieldSpell == result) return 0;
    Ov002_QueueSetFieldSpell(result);
    return 1;
}
