typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
struct Card { u32 id:13; u32 rest:19; u32 pad4; u16 status; u16 padA; u32 mask; u32 flags; };
struct Side { char pad0[0x1c]; u32 count; char pad20[0x10]; struct Card cards[11]; char pad10c[10]; u16 head; char pad118[0x670]; u16 list[112]; };
extern struct Side data_ov002_022cf16c[];
extern char data_ov002_022cf282[];
struct Node { u16 loc; u16 type:4; u16 rest:12; u16 pad; u16 next; };
extern struct Node data_ov002_022d0650[];
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_IsTrapMonster(int a0, int a1);
extern int Ov002_GetSlotEffectValue(int player, int slot, int effectId);
int Ov002_IsZoneUsable(int side, int slot) {
    u16 next;
    int i, a, b, id;
    u32 n;
    int j;
    struct Side *row;
    u16 loc;
    char *p;
    u32 flags;

    struct Node *node;
    if (slot <= 4) {
        int bit = slot + (side << 4);
        for (i = 0; i < 2; i++) {
            row = &data_ov002_022cf16c[i & 1];
            next = row->head;
            while (next) {
                node = &data_ov002_022d0650[next];
                next = node->next;
                if (node->type == 6) {
                    a = (u8)node->loc;
                    b = (u8)(node->loc >> 8);
                    id = Ov002_GetSlotCardId(a,b);
                    switch (id) {
                    case 0x1432: case 0x17ee:
                        p = (char *)&data_ov002_022cf16c[a & 1] + b * 0x14;
                        if (*(u32 *)(p + 0x3c) & (1 << bit)) {
                            flags = *(u32 *)(p + 0x40);
                            if (*(u16 *)(p + 0x38) & ~((flags >> 6) & 1) & ~(((flags >> 1) | (flags >> 2)) & 1)) return 0;
                        }
                        break;
                    }
                }
            }
            n = row->count;
            for (j = 0; j < n; j++) {
                loc = row->list[j];
                if ((u8)loc == 0x40) {
                    a = (u8)(loc >> 8);
                    if (side == ((u32)(a & 0xf) % 2) && slot == (u8)((a & 0xf0) >> 4)) return 0;
                }
            }
        }
    } else {
        int y, target, x;

        next = *(u16 *)(data_ov002_022cf282 + ((1-side) & 1) * 0x868);
        while (next) {
            node = &data_ov002_022d0650[next];
            next = node->next;
            if (node->type == 6) {
                loc = node->loc;
                a = (u8)loc;
                b = (u8)(loc >> 8);
                id = data_ov002_022cf16c[a & 1].cards[b].id;
                switch (id) {
                case 0x1aa9:
                  if (data_ov002_022cf16c[a & 1].cards[b].mask & (1 << (slot + 16))) {
                    u16 status = data_ov002_022cf16c[a & 1].cards[b].status;
                    flags = data_ov002_022cf16c[a & 1].cards[b].flags;
                    if (status & ~((flags >> 6) & 1) & ~(((flags >> 1) | (flags >> 2)) & 1)) return 0;
                  }
                  break;
                }
            }
        }
        target = (u16)((u8)side | ((u8)slot << 8));
        for (x = 0; x < 2; x++) {
            for (y = 0; y <= 4; y++) {
                if (Ov002_IsTrapMonster(x,y)) {
                    if (target == Ov002_GetSlotEffectValue(x,y,0x1472)) return 0;
                }
            }
        }
    }
    return 1;
}
