#include "game/card_ids.h"
#include "../game/ov002_duel.h"

struct Node0223def4 { char _pad[8]; u16 arr8[5]; u16 f18; };
struct Self {
    u16 id;
    u16 side:1; u16 slot:5; u16 kind:6; u16 rest2:4;
    u16 flag:1; u16 pad4:5; u16 value:9; u16 rest4:1;
    u16 f6, f8, fa, fc, fe, f10, f12;
    union { struct { unsigned index:9; unsigned rest:23; } b; struct { unsigned low:16; unsigned high:16; } h; } f14;
};

extern unsigned int Card_GetLevel(int id);
extern int Ov002_GetEquippedSlot(int player, int slot);
extern int Ov002_GetSlotAttack(int a, int b);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_GetTargetCopy(struct Node0223def4 *effect, int index);
int Ov002_GetCardListArgument(struct Self *self) {
    switch (self->id) {
    case 0x140b: case 0x15a3: case 0x1768: case 0x1a8d:
        return self->f8;
    case 0x164a: case 0x16bc: case 0x1745: case 0x1a03:
        return self->slot;
    case 0x169f:
        return Card_GetLevel(data_ov002_022cf08c.records[self->f14.b.index].id);
    case 0x17f5: case INFERNO_RECKLESS_SUMMON: case 0x19dc: case 0x19dd:
        return self->fa;
    case 0x179a: case 0x18c5:
        return self->value;
    case 0x187f:
        return data_ov002_022cf08c.records[self->f14.b.index].id;
    case 0x1927:
        return self->fa;
    case 0x1971:
        return self->f14.b.index;
    case 0x197c: {
        int v = Ov002_GetEquippedSlot(self->side, self->slot);
        return Ov002_GetSlotAttack((unsigned char)v, (unsigned char)((u16)v >> 8)) | 0x10000000;
    }
    case 0x19b6:
        if (self->kind == 15) return self->f14.h.low;
        break;
    case 0x19d8: {
        int v;
        if (self->f8 != 0) return self->f8;
        v = Ov002_GetEquippedSlot(self->side, self->slot);
        return Ov002_GetSlotCardId((unsigned char)v, (unsigned char)((u16)v >> 8));
    }
    case 0x1a16:
        return Card_GetLevel(data_ov002_022cf08c.records[self->f14.b.index].id);
    case 0x1a98:
        return self->fc;
    case 0x1b27:
        if (!self->flag) return 0;
        return Card_GetLevel(data_ov002_022cf08c.records[Ov002_GetTargetCopy((struct Node0223def4 *)self, 0)].id);
    }
    return 0;
}
