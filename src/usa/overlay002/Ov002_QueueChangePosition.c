#include "../game/ov002_duel.h"

struct Payload { u32 value:9; u32 player:1; u32 index:4; u32 empty:1; u32 change:1; u32 other:1; u32 zero:1; u32 rest:14; };
union PayloadWord { struct Payload b; u32 bits; };

extern int Ov002_GetSlotCardId(int a, int b);
extern int Card_GetFlipKind(int a);
extern int Ov002_CountActiveCards(int id);
extern void Ov002_QueueCommand(u16 a, u16 b, u16 c, u16 d);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern void Ov002_QueueRemoveSlotEffect(int a, int b, int c, int d);
extern void Ov002_AddPlayerEffect(int player, int a, int b, int c);
extern void Ov002_QueueSetSlotFlag(int a, int b, int c, int d);

extern int func_ov002_021e2fc4(int a, int b, int c);
extern void func_ov002_02244efc(int a, u32 b);
int Ov002_QueueChangePosition(int player, int idx, int active, int limit, int self, int other) {
    int id = Ov002_GetSlotCardId(player, idx);
    int old, empty, raw;
    union PayloadWord payload;
    if (idx >= 5) return 0;
    if (id != 0) {
        raw = data_ov002_022cf08c.players[player & 1].slots[idx].value;
        old = data_ov002_022cf08c.players[player & 1].slots[idx].active;
        empty = raw == 0;
        payload.b.player = player;
        payload.b.index = idx;
        payload.b.empty = empty;
        payload.b.change = old ^ active;
        payload.b.value = data_ov002_022cf08c.players[player & 1].slots[idx].card.index * 2 + data_ov002_022cf08c.players[player & 1].slots[idx].card.player;
        payload.b.other = other;
        payload.b.zero = 0;
        if (limit != 0) limit = limit <= Card_GetFlipKind(id);
        Ov002_QueueCommand((player ? 0x8000 : 0) | 0x34, idx, active, self == 0);
        if (self == 0) Ov002_QueueSetSlotFlag(player, idx, 0x15, 1);
        if ((active == 0 && old != 0) || (active != 0 && old == 0)) {
            if (!empty) {
                if (id == 0x1005)
                    func_ov002_021e2fc4(((((u32)player << 31) & 0x80000000) | 0x6200000) | 0x10000000 | ((idx << 16) & 0x1f0000) | (u16)id, (u16)payload.b.value, payload.bits);
            } else {
                switch (id) {
                case 0x101e: case 0x1048: case 0x1197: case 0x1868:
                    func_ov002_021e2fc4(((((u32)player << 31) & 0x80000000) | 0x6200000) | 0x10000000 | ((idx << 16) & 0x1f0000) | (u16)id, (u16)payload.b.value, payload.bits);
                    break;
                }
            }
        }
        if (limit && active != 0 && old == 0 && Card_GetFlipKind(id) != 0) {
            if ((id == 0x1174 || id == 0x133b) && Ov002_CountActiveCards(0x148e) == 0)
                Ov002_QueueAddSlotEffect(player, idx, 0x1174, 2, 0);
            data_ov002_022cf08c.players[player & 1].slots[idx].active = 1;
            func_ov002_021e2fc4(((((u32)player << 31) & 0x80000000) | 0x6200000) | 0x10000000 | ((idx << 16) & 0x1f0000) | (u16)id, (u16)payload.b.value, payload.bits);
            data_ov002_022cf08c.players[player & 1].slots[idx].active = 0;
        }
        if (empty) {
            int current = data_ov002_022cf08c.players[player & 1].slots[idx].chain;
            if (current != 0) {
                do {
                    Ov002Node *node = &data_ov002_022cf08c.nodes[current];
                    current = node->next;
                    if (node->kind < 6 && node->pair == 0x1a0b)
                        Ov002_AddPlayerEffect(node->value, 0x1a0b, 1, 0);
                } while (current != 0);
            }
            Ov002_QueueRemoveSlotEffect(player, idx, 0x1a0b, 1);
        }
        if (active != 0 && old != 0) func_ov002_02244efc(9, payload.bits);
        else func_ov002_02244efc(11, payload.bits);
        return 1;
    }
    return 0;
}
