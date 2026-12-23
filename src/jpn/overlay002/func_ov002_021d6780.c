typedef unsigned int u32;
typedef unsigned short u16;
struct Slot { u32 id:13; u32 flag:1; u32 pad:8; u32 value:8; u32 tail:2; };
struct Payload { u32 value:9; u32 player:1; u32 index:4; u32 empty:1; u32 change:1; u32 other:1; u32 zero:1; u32 rest:14; };
union PayloadWord { struct Payload b; u32 bits; };
struct Node { u16 id; u16 kind:4; u16 pad:12; u16 owner; u16 next; };
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf0c2[];
extern char data_ov002_022cf0c4[];
extern char data_ov002_022cf0c6[];
extern struct Node data_ov002_022d0570[];
extern int func_ov002_021b9dec(int a, int b);
extern int func_0202f994(int a);
extern int func_ov002_021baf88(int id);
extern void func_ov002_021d46ac(u16 a, u16 b, u16 c, u16 d);
extern int func_ov002_021d58dc(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern void func_ov002_021d5a90(int a, int b, int c, int d);
extern void func_ov002_021e267c(int player, int a, int b, int c);
extern void func_ov002_021e2ca4(int a, int b, int c, int d);

extern int func_ov002_021e2fc4(int a, int b, int c);
extern void func_ov002_02244efc(int a, u32 b);
int func_ov002_021d6780(int player, int idx, int active, int limit, int self, int other) {
    int id = func_ov002_021b9dec(player, idx);
    int off, roff, old, empty, raw;
    union PayloadWord payload;
    if (idx >= 5) return 0;
    if (id != 0) {
        roff = idx * 20;
        off = (player & 1) * 0x868;
        raw = *(u16 *)(data_ov002_022cf0c2 + off + roff);
        old = *(u16 *)(data_ov002_022cf0c4 + off + roff);
        empty = raw == 0;
        payload.b.player = player;
        payload.b.index = idx;
        payload.b.empty = empty;
        payload.b.change = old ^ active;
        payload.b.value = ((struct Slot *)(data_ov002_022cf08c + off + 0x30 + roff))->value * 2 + ((struct Slot *)(data_ov002_022cf08c + off + 0x30 + roff))->flag;
        payload.b.other = other;
        payload.b.zero = 0;
        if (limit != 0) limit = limit <= func_0202f994(id);
        func_ov002_021d46ac((player ? 0x8000 : 0) | 0x34, idx, active, self == 0);
        if (self == 0) func_ov002_021e2ca4(player, idx, 0x15, 1);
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
        if (limit && active != 0 && old == 0 && func_0202f994(id) != 0) {
            if ((id == 0x1174 || id == 0x133b) && func_ov002_021baf88(0x148e) == 0)
                func_ov002_021d58dc(player, idx, 0x1174, 2, 0);
            *(u16 *)(data_ov002_022cf0c4 + off + roff) = 1;
            func_ov002_021e2fc4(((((u32)player << 31) & 0x80000000) | 0x6200000) | 0x10000000 | ((idx << 16) & 0x1f0000) | (u16)id, (u16)payload.b.value, payload.bits);
            *(u16 *)(data_ov002_022cf0c4 + off + roff) = 0;
        }
        if (empty) {
            int current = *(u16 *)(data_ov002_022cf0c6 + off + roff);
            if (current != 0) {
                do {
                    struct Node *node = &data_ov002_022d0570[current];
                    current = node->next;
                    if (node->kind < 6 && node->id == 0x1a0b)
                        func_ov002_021e267c(node->owner, 0x1a0b, 1, 0);
                } while (current != 0);
            }
            func_ov002_021d5a90(player, idx, 0x1a0b, 1);
        }
        if (active != 0 && old != 0) func_ov002_02244efc(9, payload.bits);
        else func_ov002_02244efc(11, payload.bits);
        return 1;
    }
    return 0;
}





