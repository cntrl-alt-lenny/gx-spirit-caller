#include "../game/ov002_duel.h"

extern int func_0202df24(int a, int b);
extern void func_ov002_021d46ac(u16 a, u16 b, u16 c, u16 d);
extern void func_ov002_02244efc(int a, u32 b);
void func_ov002_021e1830(int arg0, int arg1, int arg2, int arg3) {
    Ov002CardWord *q;
    int count;
    u32 i;
    u32 j;
    Ov002CardWord *p;
    Ov002Player *s;
    count = 0; i = 0;
    if (i < data_ov002_022cf08c.players[arg0 & 1].deckCount) {
      s = &data_ov002_022cf08c.players[arg0 & 1]; p = s->deck;
      do {
        if (func_0202df24(p->id, arg1)) {
            if (arg2 == 0 && count != 0) break;
            int flag = arg3 ? 1 : 0;
            int packed = (arg0 ? 0x8000 : 0) | 0x33;
            u32 index = p->player + (p->index << 1);
            count++;
            func_ov002_021d46ac((u16)packed, 13, (u16)flag, (u16)index);
        }
        p++; i++;
      } while (i < s->deckCount);
    }
    j = 0;
    if (j < data_ov002_022cf08c.players[arg0 & 1].extraCount) {
      s = &data_ov002_022cf08c.players[arg0 & 1]; q = s->extra;
      do {
        if (func_0202df24(q->id, arg1)) {
            if (arg2 == 0 && count != 0) break;
            int flag = arg3 ? 1 : 0;
            int packed = (arg0 ? 0x8000 : 0) | 0x33;
            u32 index = q->player + (q->index << 1);
            count++;
            func_ov002_021d46ac((u16)packed, 12, (u16)flag, (u16)index);
        }
        q++; j++;
      } while (j < s->extraCount);
    }
    if (count) func_ov002_02244efc(0x24, 0);
}
