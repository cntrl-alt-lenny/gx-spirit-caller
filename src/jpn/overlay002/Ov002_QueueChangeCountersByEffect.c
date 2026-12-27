#include "game/ov002_command_ids.h"

#include "../game/ov002_duel.h"

extern int Ov002_CountSlotEffects(int player, int slot, int effectId);
extern void Ov002_QueueCommand(u16 command, u16 a1, u16 a2, u16 a3);
extern int Ov002_DestroySlotByCardId(int arg0, int arg1, int arg2, int arg3);
void Ov002_QueueChangeCountersByEffect(int a, int b, int c, int d)
{
    int v = Ov002_CountSlotEffects(a,b,d);
    u16 n;
    Ov002_QueueCommand((a != 0 ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_CHANGE_COUNTERS, b, (short)c,
            d);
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
                    Ov002_DestroySlotByCardId(player,row,0,0);
                }
            }
        }
    }
}
