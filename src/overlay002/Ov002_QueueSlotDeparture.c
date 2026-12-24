typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct { u32 id:13; u32 owner:1; u32 rest:8; u32 pos:8; u32 top:2; } Card;
typedef struct { u32 pos:9; u32 side:1; u32 slot:4; u32 a:1; u32 special:1; u32 unused:1; u32 b:1; u32 owner:1; u32 kind:4; u32 no_check:1; u32 tail:8; } Event;
typedef struct { Card card; char pad[16]; } Entry;
typedef struct { char pad[0x30]; Entry entries[100]; char tail[104]; } Row;
extern Row data_ov002_022cf16c[];
extern unsigned char data_ov002_022cf1ac[];
extern unsigned char data_ov002_022cf1a2[];
extern unsigned char data_ov002_022cf1a4[];
extern unsigned char data_ov002_022cf178[];
extern struct Global { char pad[0xd4]; u32 busy; u32 rules; } data_ov002_022d016c;
extern int data_ov002_022ce93c[];
extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetIcon(int id);
extern int Card_IsMonster(int x);
extern int Card_IsToken(int unused0);
extern int func_ov002_021b30ac(int, int, int);
extern u16 func_ov002_021b39c4(int a, int b, int c);
extern int Ov002_SlotHasEffect(int, int, int);
extern int Ov002_IsCardActiveAt(int, int, int);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_IsUnaffectedBySpell(int a, int b, int c);
extern int Ov002_IsUnaffectedByTrap(int a, int b, int c);
extern void Ov002_QueueCommand(u16 a0, u16 a1, u16 a2, u16 a3);
extern void func_ov002_021d9828(Event, Card *, int, int);
extern void Ov002_QueueDependentDepartures(Card *, int, int, int);
extern void func_ov002_02244fe4(int a, u32 b);
int Ov002_QueueSlotDeparture(int side, int slot, int kind, int flags, int cause) {
    int id, pos, mask;
    int sidebit = side & 1;
    int off = sidebit * 0x868;
    int index = slot * 20;
    Card *base = (Card *)((char *)data_ov002_022cf16c + off + 0x30);
    id = ((Card *)((char *)base + index))->id;
    int flip, check, special, extra;
    if (!(flags & 0x10000)) {
        if (Card_GetType(cause) == 0x16) {
            if (Ov002_IsUnaffectedBySpell(side, slot, (flags & 1) > 0)) return 0;
        } else if (Card_GetType(cause) == 0x17) {
            if (Ov002_IsUnaffectedByTrap(side, slot, (flags & 1) > 0)) return 0;
        }
    }
    if (slot <= 4 && (flags & 2)) {
        if (func_ov002_021b30ac(side, slot, 0x1825)) {
            int v = func_ov002_021b39c4(side, slot, 1);
            Ov002_QueueSlotDeparture((u8)v, (u8)((u16)v >> 8), 14, 2, 0);
            return 0;
        }
    }
    if (slot >= 5 && (flags & 2) && cause) {
        if (Ov002_SlotHasEffect(side, slot, 0x1513)) return 0;
    }
    if (kind != 14 && kind != 15) {
        if ((*(u32 *)(data_ov002_022cf1ac + off + index) >> 3) & 1) {
            if (cause != 0x14fb && cause != 0x19e1) return 0;
        }
    }
    if (id != 0) {
        mask = 1 << (slot + (side << 4));
        if (!(data_ov002_022d016c.busy & mask)) {
            u32 inneroff = (u32)sidebit * 0x868;
            u32 innerindex = (u32)slot * 20;
            flip = (flags & 1) != 0;
            pos = ((Card *)((char *)data_ov002_022cf16c + inneroff + 0x30 + innerindex))->owner + (((Card *)((char *)data_ov002_022cf16c + inneroff + 0x30 + innerindex))->pos << 1);
            check = !(flags & 8);
            extra = kind == 14 && !Card_IsToken(id);
            special = (flags & 2) != 0;
            Event event = {0};
            if (kind == 14) {
                if (data_ov002_022d016c.rules & 1) kind = 15;
                if ((data_ov002_022d016c.rules & 2) && Card_IsMonster(id)) kind = 15;
                if ((data_ov002_022d016c.rules & 4) && !(pos & 1)) kind = 15;
                if ((data_ov002_022d016c.rules & 8) && (pos & 1) == 1) kind = 15;
                if (kind == 15) extra = 0;
            }
            if (check && kind > 10 && Ov002_IsCardActiveAt(side, slot, 0x16f8)) { kind = 15; extra = 0; }
            if (Card_GetIcon(cause) == 6 && Ov002_CountActiveCards(0x19da)) { kind = 13; extra = 0; }
            if (check && kind == 11 && Card_IsMonster(id) && Ov002_CountActiveCards(0x1afc)) kind = 15;
            event.pos = pos;
            event.side = side;
            event.slot = slot;
            event.a = *(u16 *)(data_ov002_022cf1a2 + inneroff + innerindex);
            event.b = *(u16 *)(data_ov002_022cf1a4 + inneroff + innerindex);
            event.owner = side ^ flip;
            event.special = special;
            event.no_check = check == 0;
            event.kind = kind;
            data_ov002_022d016c.busy |= mask;
            if (flags & 0x30) Ov002_QueueCommand((side ? 0x8000 : 0) | 0x4c, slot, data_ov002_022ce93c[slot], event.pos);
            if (flags & 0x1000) {
                Ov002_QueueCommand((side ? 0x8000 : 0) | 0x46, slot, kind, event.pos);
            } else if (special) {
                Ov002_QueueCommand((side ? 0x8000 : 0) | 0x31, slot, (u8)kind | ((u8)((u8)(flip & 15) | ((u8)(event.no_check & 15) << 4)) << 8), event.pos);
            } else if (kind <= 10) {
                int swap = (flags & 0x40000) > 0;
                Ov002_QueueCommand((side ? 0x8000 : 0) | 0x3d, (u8)side | ((u8)slot << 8), (u8)(side ^ swap) | ((u8)kind << 8), 0);
            } else if (Card_IsToken(id)) {
                Ov002_QueueCommand((side ? 0x8000 : 0) | 0x31, slot, 0x10, event.pos);
            } else if (kind == 15) {
                if (flags & 0x20) flags = (flags & ~0x20) | 0x10;
                Ov002_QueueCommand((side ? 0x8000 : 0) | 0x33, slot & 255, flags, event.pos);
            } else {
                int owner = ((flags & 0x40000) > 0) ^ ((Card *)((char *)base + index))->owner;
                int value = 0;
                switch (kind) {
                case 11: value = *(int *)(data_ov002_022cf178 + (owner & 1) * 0x868); break;
                case 12: value = 1; break;
                case 13: if (flags & 0x800000) value = 1; break;
                case 14: value = 1; break;
                }
                Ov002_QueueCommand(0x40, sidebit | ((slot & 31) << 1), (owner & 1) | ((kind & 31) << 1) | ((value & 1023) << 6), flags);
            }
            if (kind > 10) {
                func_ov002_021d9828(event, (Card *)((char *)base + index), cause, flags | (cause ? 0x80000 : 0));
                if (!Card_IsToken(id)) func_ov002_02244fe4(0x1b, (*(u32 *)&event));
            }
            Ov002_QueueDependentDepartures((Card *)((char *)base + index), side, slot, flags | (extra ? 0x1400000 : 0));
            return 1;
        }
    }
    return 0;
}
