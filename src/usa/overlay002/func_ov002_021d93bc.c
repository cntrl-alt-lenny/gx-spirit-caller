#include "../game/ov002_duel.h"

extern int func_ov002_021b3d48(int arg0, int arg1, int arg2);
extern void func_ov002_021d46ac(u16 a0, u16 a1, u16 a2, u16 a3);
extern int func_ov002_021de390(int arg0, int arg1, int arg2, int arg3);
void func_ov002_021d93bc(int a, int b, int c, int d)
{
    int v = func_ov002_021b3d48(a,b,d);
    u16 n;
    func_ov002_021d46ac((a != 0 ? 0x8000 : 0) | 0x3c, b, (short)c, d);
    if (d != 0x1a90) return;
    if (v + c > 0) return;
    n = data_ov002_022cf08c.players[a & 1].slots[b].chain;
    while (n != 0) {
        Ov002Node *p = &data_ov002_022cf08c.nodes[n];
        int kind = p->kind;
        n = p->next;
        if (kind == 7) {
            int player = (unsigned char)p->pair;
            int row = (unsigned char)(p->pair >> 8);
            if (data_ov002_022cf08c.players[player & 1].slots[row].card.id == 0x1a9c) {
                u32 f = data_ov002_022cf08c.players[player & 1].slots[row].flags;
                u16 h = data_ov002_022cf08c.players[player & 1].slots[row].active;
                if (h & ~((f >> 6) & 1) & ~(((f >> 1) | (f >> 2)) & 1)) {
                    func_ov002_021de390(player,row,0,0);
                }
            }
        }
    }
}
