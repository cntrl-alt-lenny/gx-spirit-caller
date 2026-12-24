#include "../game/ov002_duel.h"

extern void Ov002_QueueCommand(u16 a0,u16 a1,u16 a2,u16 a3);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
void Ov002_QueueMoveCopyToSlotWithEffects(int a0,int a1,int a2,int a3,int a4,int a5,int a6) {
    unsigned side = a3 & 1;
    unsigned cur;
    Ov002_QueueCommand(0x41,
        (u16)((a0 & 1) | ((unsigned)(a1 << 27) >> 26) | ((unsigned)(a2 << 22) >> 16)),
        (u16)(side | ((unsigned)(a4 << 27) >> 26)),
        (u16)((u8)a5 | ((u8)a6 << 8)));
    cur = data_ov002_022cf08c.players[side].slots[11].chain;
    if (cur == 0) return;
    do {
        Ov002Node *e = &data_ov002_022cf08c.nodes[cur];
        unsigned kind = e->kind;
        cur = e->next;
        if (kind < 6) {
            switch (e->pair) {
            case 0x17d2: case 0x17d5: case 0x1814: case 0x1822:
            case 0x185e: case 0x18af: case 0x1a1f: case 0x1a20:
            case 0x1a21: case 0x1ad7: case 0x1ad8:
                if (e->value == a2)
                    Ov002_QueueAddSlotEffect(a3,a4,e->pair,(u16)((kind & 15) | ((u8)(e->unk2 & 15) << 4)),0);
                break;
            }
        }
    } while (cur != 0);
}
