#include "../game/ov002_duel.h"

extern int func_ov002_021b9d20(int arg0, int arg1);
extern int Ov002_GetSlotCardId(int a, int b);
extern int Card_GetMaxCounters(int x);
extern int Ov002_IsCardActiveAt(int a0, int a1, int a2);
extern void Ov002_QueueCommand(u16 a0, u16 a1, u16 a2, u16 a3);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern int func_ov002_021e2fc4(int arg0, int arg1, int arg2);
void func_ov002_021d90f0(int a, int b, int c) {
    int v = func_ov002_021b9d20(a,b);
    int limit = Card_GetMaxCounters(Ov002_GetSlotCardId(a,b));
    if (limit == 0) return;
    if (c > 0) {
        if ((data_ov002_022cf08c.players[a & 1].slots[b].flags >> 6) & 1) return;
        if (v < limit) {
            Ov002_QueueCommand((u16)((a ? 0x8000 : 0) | 0x3c), (u16)b, (short)c, 0);
        }
        if (Ov002_IsCardActiveAt(a,b,0x1817) && v < 5 && v + c >= 5) {
            Ov002_QueueAddSlotEffect(a,b,0x181a,(u16)(((unsigned char)((data_ov002_022cf08c.turnPlayer == a) + 1) << 4) | 2),0);
        }
        if (Ov002_IsCardActiveAt(a,b,0x16de) && v < 4 && v + c >= 4) {
            Ov002CardWord *p = &data_ov002_022cf08c.players[a & 1].slots[b].card;
            u32 sign = ((u32)a << 31) & 0x80000000;
            u16 id = p->id;
            u16 power = p->index * 2 + p->player;
            sign |= 0x200000;
            sign |= ((u32)b << 16) & 0x1f0000;
            sign |= id;
            func_ov002_021e2fc4(sign, power, 0);
        }
    } else if (v > 0) {
        Ov002_QueueCommand((u16)((a ? 0x8000 : 0) | 0x3c), (u16)b, (short)c, 0);
    }
}
