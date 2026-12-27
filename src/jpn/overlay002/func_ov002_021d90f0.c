#include "game/ov002_command_ids.h"

#include "../game/ov002_duel.h"

extern int func_ov002_021b9d20(int arg0, int arg1);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Card_GetMaxCounters(int card);
extern int Ov002_IsCardActiveAt(int player, int slot, int id);
extern void Ov002_QueueCommand(u16 command, u16 a1, u16 a2, u16 a3);
extern void Ov002_QueueAddSlotEffect(int player, int slot, unsigned short effect, int kind,
        unsigned short value);
extern int Ov002_TryTriggerEffect(int trigger, int copy, int value);
void func_ov002_021d90f0(int a, int b, int c) {
    int v = func_ov002_021b9d20(a,b);
    int limit = Card_GetMaxCounters(Ov002_GetSlotCardId(a,b));
    if (limit == 0) return;
    if (c > 0) {
        if ((data_ov002_022cf08c.players[a & 1].slots[b].flags >> 6) & 1) return;
        if (v < limit) {
            Ov002_QueueCommand((u16)((a ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_CHANGE_COUNTERS),
                    (u16)b, (short)c, 0);
        }
        if (Ov002_IsCardActiveAt(a,b,0x1817) && v < 5 && v + c >= 5) {
            Ov002_QueueAddSlotEffect(a,b,0x181a,(u16)(((unsigned char)((data_ov002_022cf08c.turnPlayer == a) + 1) << 4) | 2),0);
        }
        if (Ov002_IsCardActiveAt(a,b,0x16de) && v < 4 && v + c >= 4) {
            Ov002CardWord *p = &data_ov002_022cf08c.players[a & 1].slots[b].card;
            u32 trigger = ((u32)a << 31) & 0x80000000;
            u16 id = p->id;
            u16 copy = p->index * 2 + p->player;
            trigger |= 0x200000;
            trigger |= ((u32)b << 16) & 0x1f0000;
            trigger |= id;
            Ov002_TryTriggerEffect(trigger, copy, 0);
        }
    } else if (v > 0) {
        Ov002_QueueCommand((u16)((a ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_CHANGE_COUNTERS), (u16)b,
                (short)c, 0);
    }
}
