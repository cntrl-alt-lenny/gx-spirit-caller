typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u32;

struct Self {
    u16 kind;
    u16 owner:1, slot:5, category:6, mode:2, reverse:1, rest:1;
    u16 pad4;
    u16 count:8, rest6:8;
    u16 arr8[5], f18;
    int f20;
};
struct node;
struct Card {
    u32 id:13, rest:19;
    u16 pad4, position;
    char pad8[8];
    u32 flags;
};
struct Player {
    int life;
    char pad[44];
    struct Card cards[100];
    char tail[104];
};
struct Battle {
    int side[2];
    char pad[20];
    int slot[2];
};
struct State {
    char pad[0xcec];
    int turn;
    char gap[8];
    u32 phase;
};
struct Selection {
    int player;
    char pad[480];
    u32 values[5];
};
extern struct Player data_ov002_022cf08c[];
extern struct Battle data_ov002_022cd314;
extern struct State data_ov002_022d008c;
extern struct Selection data_ov002_022cd444;

extern int func_02030538(int a);
extern int func_ov002_021bab58(int arg0, int arg1);
extern int func_ov002_021bd514(int a, int b);
extern int func_ov002_021c8390(int a, int b);
extern int func_ov002_021c83c8(int a, int b);
extern void func_ov002_0223dbd0(struct Self *self, int side, int slot);
extern u16 func_ov002_0223dda4(struct node *arg0, int arg1);
extern int func_ov002_02253600(int player, int arg1, int arg2);
extern int func_ov002_022575f0(int arg0);
extern void func_ov002_0227afa0(int arg, int a, int b);
extern int func_ov002_02280a64(int a, int player, int skip, int attack, int defense);
extern int func_ov002_02280ce4(struct Self *self, int player, int skip, int flag);
extern int func_ov002_0228c474(int player, u32 mask, int attack, int defense);
extern int func_ov002_0228c5f0(int player, u32 mask, int filter);
/* This wrapper forwards the slot from 0228c474 in r0. */
extern int func_ov002_0228c70c(int a, int b, int c, int d, int e);
extern int func_ov002_0228c754(int arg0, u32 mask, int (*callback)(int, int));
extern int func_ov002_0228ccb0(int player, u32 mask, int flag);
extern int func_ov002_0228ce84(int a, u32 mask);
extern int func_ov002_0228d788(void *name, int arg1);
extern int func_ov002_0228d8dc(int player, int idx);
extern int func_ov002_0228d944(int player, int idx);
/* These scoring callbacks receive the player and slot from 0228c754. */
extern int func_ov002_0228da7c(int player, int idx);
extern int func_ov002_0228da88(int a0, int idx);
extern int func_ov002_0228dc74(int player, int idx);
extern int func_ov002_0228dc98(int arg0, int arg1);
extern int func_ov002_0228dcd0(int a, int b);
extern int func_ov002_0228dcf4(int arg0, int arg1);

int func_ov002_0228de2c(struct Self *self, struct Self *prev, int card)
{
    int slot, side, otherOffset, j;
    u32 mask = func_ov002_022575f0((int)self);
    if (!mask) return 1;
    data_ov002_022cd444.player = self->owner ^ self->reverse;
    switch (card) {
    case 0x1103:
    case 0x1243:
    case 0x1330:
    case 0x14b2:
    case 0x14be:
    case 0x14eb:
    case 0x171a:
        if (data_ov002_022cd314.side[0] == 1 - self->owner) {
            if (mask & (1u << (data_ov002_022cd314.slot[0] + (data_ov002_022cd314.side[0]) * 16))) {
                func_ov002_0223dbd0(self, data_ov002_022cd314.side[0], data_ov002_022cd314.slot[0]); return 1;
            }
        } else {
            if (mask & (1u << (data_ov002_022cd314.slot[1] + (data_ov002_022cd314.side[1]) * 16))) {
                func_ov002_0223dbd0(self, data_ov002_022cd314.side[1], data_ov002_022cd314.slot[1]); return 1;
            }
        }
        break;
    case 0x1362:
    case 0x1420:
        if (mask & (1u << (data_ov002_022cd314.slot[1] + (data_ov002_022cd314.side[1]) * 16))) {
            func_ov002_0223dbd0(self, self->owner, data_ov002_022cd314.slot[1]); return 1;
        }
        break;
    case 0x10d3:
    case 0x13e3:
    case 0x13e9:
    case 0x1842:
        side = self->owner;
        switch (self->kind) {
        case 0x1237:
            if (data_ov002_022cf08c[side & 1].life > data_ov002_022cf08c[(1 - side) & 1].life)
                side = 1 - side;
            break;
        case 0x130d:
        case 0x130e:
        case 0x13e3:
        case 0x13e9:
        case 0x13ea:
        case 0x13f3:
        case 0x149d:
        case 0x1842:
        case 0x18d1:
            side = 1 - side;
            break;
        case 0x1980:
            if (data_ov002_022cd314.side[1] == side && (mask & (1u << (data_ov002_022cd314.slot[1] + (data_ov002_022cd314.side[1]) * 16)))) {
                func_ov002_0223dbd0(self, side, data_ov002_022cd314.slot[1]); return 1;
            }
            break;
        case 0x1959:
            slot = func_ov002_0228c754(side, mask, func_ov002_021bd514);
            if (slot >= 0) { func_ov002_0223dbd0(self, side, slot); return 1; }
            break;
        }
        slot = func_ov002_02280ce4(self, side, -1, 1);
        if (slot >= 0) { func_ov002_0223dbd0(self, side, slot); return 1; }
        side = 1 - side;
        slot = func_ov002_02280ce4(self, side, -1, 1);
        if (slot >= 0) { func_ov002_0223dbd0(self, side, slot); return 1; }
        break;
    case 0x132d:
        if ((data_ov002_022d008c.turn != self->owner && data_ov002_022d008c.phase == 5) ||
            (data_ov002_022d008c.turn == self->owner && data_ov002_022d008c.phase <= 1)) {
            slot = func_ov002_021bab58(self->owner, 0x1539);
            if (slot >= 0) { func_ov002_0223dbd0(self, self->owner, slot); return 1; }
        }
        /* fall through */
    case 0xffa:
    case 0x1005:
    case 0x101e:
    case 0x1086:
    case 0x117b:
    case 0x119a:
    case 0x119b:
    case 0x1253:
    case 0x128d:
    case 0x128e:
    case 0x1298:
    case 0x12e6:
    case 0x12eb:
    case 0x12f8:
    case 0x134b:
    case 0x134c:
    case 0x134d:
    case 0x137c:
    case 0x1388:
    case 0x142e:
    case 0x147e:
    case 0x14c3:
    case 0x14cb:
    case 0x14e1:
    case 0x152a:
    case 0x152b:
    case 0x156c:
    case 0x15a8:
    case 0x15b1:
    case 0x15b4:
    case 0x15f9:
    case 0x15fa:
    case 0x1617:
    case 0x161e:
    case 0x164b:
    case 0x166f:
    case 0x1718:
    case 0x174c:
    case 0x174d:
    case 0x179a:
    case 0x17da:
    case 0x18bb:
    case 0x18f8:
    case 0x1962:
    case 0x1970:
    case 0x19f3:
    case 0x19f4:
    case 0x1a09:
    case 0x1a1e:
    case 0x1a9a:
        slot = func_ov002_0228ccb0(1 - self->owner, mask, 1);
        if (slot >= 0) { func_ov002_0223dbd0(self, 1 - self->owner, slot); return 1; }
        slot = func_ov002_0228ce84(self->owner, mask);
        if (slot >= 0) { func_ov002_0223dbd0(self, self->owner, slot); return 1; }
        break;
    case 0x11c3:
    case 0x1227:
    case 0x1281:
    case 0x1284:
    case 0x12fc:
    case 0x1322:
    case 0x13b0:
    case 0x1466:
    case 0x15e9:
    case 0x1656:
    case 0x1685:
    case 0x16ab:
    case 0x16ba:
    case 0x16cb:
    case 0x1727:
    case 0x1844:
    case 0x186e:
    case 0x18ba:
    case 0x18c6:
    case 0x19db:
    case 0x1a6d:
        slot = func_ov002_0228ccb0(1 - self->owner, mask, 0);
        if (slot >= 0) { func_ov002_0223dbd0(self, 1 - self->owner, slot); return 1; }
        slot = func_ov002_0228ce84(self->owner, mask);
        if (slot >= 0) { func_ov002_0223dbd0(self, self->owner, slot); return 1; }
        break;
    case 0x1537:
        slot = func_ov002_0228c754(self->owner, mask, func_ov002_0228d8dc);
        if (slot >= 0) { func_ov002_0223dbd0(self, self->owner, slot); return 1; }
        break;
    case 0x175d:
        slot = func_ov002_0228c754(self->owner, mask, func_ov002_0228dcd0);
        if (slot >= 0) { func_ov002_0223dbd0(self, self->owner, slot); return 1; }
        break;
    case 0x1690:
        if (data_ov002_022d008c.turn != self->owner && (mask & (1u << (self->slot + (self->owner) * 16)))) {
            func_ov002_0223dbd0(self, self->owner, self->slot); return 1;
        }
        slot = func_ov002_0228c70c((int)self, self->owner, 1, 1, -1);
        if (slot >= 0) { func_ov002_0223dbd0(self, self->owner, slot); return 1; }
        break;
    case 0x1280:
    case 0x128a:
    case 0x1391:
    case 0x13eb:
    case 0x1485:
    case 0x1487:
    case 0x15f5:
    case 0x179f:
    case 0x17b8:
        side = 1 - self->owner;
        slot = func_ov002_0228c70c((int)self, side, 1, 1, -1);
        if (slot < 0) {
            side = 1 - side;
            slot = func_ov002_0228c70c((int)self, side, -1, -1, -1);
        }
        if (slot >= 0) { func_ov002_0223dbd0(self, side, slot); return 1; }
        break;
    case 0x14b9:
    case 0x1612:
    case 0x1624:
    case 0x17fc:
    case 0x1893:
    case 0x1a0f:
    case 0x1a7c:
        side = self->owner;
        slot = func_ov002_0228c70c((int)self, side, 1, 1, -1);
        if (slot < 0) {
            side = 1 - side;
            slot = func_ov002_0228c70c((int)self, side, -1, -1, -1);
        }
        if (slot >= 0) { func_ov002_0223dbd0(self, side, slot); return 1; }
        break;
    case 0x1853:
    case 0x1945:
        slot = func_ov002_0228c70c((int)self, self->owner, 1, 0, -1);
        if (slot >= 0) { func_ov002_0223dbd0(self, self->owner, slot); return 1; }
        break;
    case 0x1669:
        slot = func_ov002_0228c5f0(self->owner, mask, -1);
        if (slot >= 0) { func_ov002_0223dbd0(self, self->owner, slot); return 1; }
        break;
    case 0x1889:
    {
        int i;
        u32 filtered = 0;
        for (i = 0; i <= 10; i++) {
            if (mask & (1u << (i + (self->owner) * 16))) {
                if (((data_ov002_022cf08c[self->owner & 1].cards[i].flags >> 22) & 1) +
                    ((data_ov002_022cf08c[self->owner & 1].cards[i].flags >> 23) & 1) &&
                    !func_02030538(data_ov002_022cf08c[self->owner & 1].cards[i].id))
                    filtered |= 1u << (i + self->owner * 16);
            }
        }
        slot = func_ov002_0228c474(self->owner, filtered, 1, 0);
        if (slot < 0)
            slot = func_ov002_0228c474(self->owner, mask, 1, 0);
        if (slot >= 0) { func_ov002_0223dbd0(self, self->owner, slot); return 1; }
        break;
    }
    case 0x12bb:
    case 0x1a0d:
    case 0x1b1e:
        slot = func_ov002_0228c754(1 - self->owner, mask, func_ov002_0228da7c);
        if (slot >= 0) { func_ov002_0223dbd0(self, 1 - self->owner, slot); return 1; }
        break;
    case 0x190e:
        slot = func_ov002_0228c754(self->owner, mask, func_ov002_0228dcf4);
        if (slot >= 0) { func_ov002_0223dbd0(self, self->owner, slot); return 1; }
        slot = func_ov002_0228c754(1 - self->owner, mask, func_ov002_0228dcf4);
        if (slot >= 0) { func_ov002_0223dbd0(self, 1 - self->owner, slot); return 1; }
        break;
    case 0x12f1:
    case 0x12f2:
    case 0x1329:
    case 0x132a:
    case 0x1492:
    case 0x16e3:
    case 0x192d:
    case 0x1a69:
        slot = data_ov002_022cd314.side[0] == self->owner ? data_ov002_022cd314.slot[0] : data_ov002_022cd314.slot[1];
        if (mask & (1u << (slot + (self->owner) * 16))) {
            func_ov002_0223dbd0(self, self->owner, slot); return 1;
        }
        return func_ov002_0228d788(self, self->owner);
    case 0x10e6:
    case 0x130a:
    case 0x1581:
    case 0x1909:
    case 0x1913:
    {
        int info[11];
        int i, offset;
        int best = 0;
        for (i = 0, offset = 0; i < 5; i++, offset += 0x14) {
            if (((struct Card *)(offset + (char *)&data_ov002_022cf08c[self->owner & 1] + 0x30))->id &&
                !*(u16 *)(offset + (char *)&data_ov002_022cf08c[self->owner & 1] + 0x36) &&
                best <= func_ov002_021c8390(self->owner, i))
                best = func_ov002_021c8390(self->owner, i);
        }
        if (!best)
            best = func_ov002_02280a64(self->owner, self->owner, -1, 1, 0);
        for (j = 0, otherOffset = 0; j < 5; j++, otherOffset += 0x14) {
            if (mask & (1u << (j + (1 - self->owner) * 16))) {
                func_ov002_0227afa0(1 - self->owner, j, (int)info);
                if (!*(u16 *)((char *)&data_ov002_022cf08c[(1 - self->owner) & 1] + otherOffset + 0x36)) {
                    if (info[5] >= best && info[6] < best) {
                        func_ov002_0223dbd0(self, 1 - self->owner, j); return 1;
                    }
                } else if (info[6] >= best && info[5] < best) {
                    func_ov002_0223dbd0(self, 1 - self->owner, j); return 1;
                }
            }
        }
        break;
    }
    case 0x13fe:
        if (data_ov002_022d008c.turn == self->owner)
            return func_ov002_0228d788(self, self->owner);
        break;
    case 0x1326:
    case 0x148d:
        return func_ov002_0228d788(self, self->owner);
    case 0x138d:
    case 0x1475:
        side = 1 - self->owner;
        slot = func_ov002_0228c70c((int)self, side, 1, 0, -1);
        if (slot < 0) {
            side = 1 - side;
            slot = func_ov002_0228c70c((int)self, side, 1, 0, -1);
        }
        if (slot >= 0) { func_ov002_0223dbd0(self, side, slot); return 1; }
        break;
    case 0x146b:
        slot = func_ov002_0228c70c((int)self, 1 - self->owner, -1, 1, -1);
        if (slot >= 0) { func_ov002_0223dbd0(self, 1 - self->owner, slot); return 1; }
        break;
    case 0x15b8:
        if (prev && prev->owner != self->owner) {
            int i;
            for (i = 0; i < prev->count; i++) {
                int pair = func_ov002_0223dda4((struct node *)prev, i);
                side = (u8)pair;
                slot = (u8)((u16)pair >> 8);
                if (side == self->owner && slot <= 4 && (mask & (1u << (slot + (side) * 16)))) {
                    func_ov002_0223dbd0(self, side, slot); return 1;
                }
            }
        }
        break;
    case 0x157a:
        slot = func_ov002_0228c754(self->owner, mask, func_ov002_0228dc74);
        if (slot >= 0) { func_ov002_0223dbd0(self, self->owner, slot); return 1; }
        break;
    case 0x188a:
        slot = func_ov002_0228c754(self->owner, mask, func_ov002_0228d944);
        if (slot >= 0) { func_ov002_0223dbd0(self, self->owner, slot); return 1; }
        break;
    case 0x1978:
    {
        for (j = 0; j < 5; j++) {
            if ((mask & (1u << (j + (self->owner) * 16))) &&
                func_ov002_02253600(self->owner, self->kind, data_ov002_022cf08c[self->owner & 1].cards[j].id)) {
                func_ov002_0223dbd0(self, self->owner, j); return 1;
            }
        }
        break;
    }
    case 0x16ce:
    {
        int i;
        for (i = 0; i < 5; i++) {
            if ((mask & (1u << (i + (self->owner) * 16))) && data_ov002_022cd444.values[i] > 1 &&
                func_ov002_021c83c8(self->owner, i)) {
                func_ov002_0223dbd0(self, self->owner, i); return 1;
            }
        }
        break;
    }
    case 0x184b:
        if (prev && prev->count == 1 &&
            (u8)((u16)(int)func_ov002_0223dda4((struct node *)prev, 0) >> 8) <= 10u) {
            int pair = func_ov002_0223dda4((struct node *)prev, 0);
            side = (u8)pair;
            slot = (u8)((u16)pair >> 8);
            if (mask & (1u << (slot + (side) * 16))) {
                func_ov002_0223dbd0(self, side, slot); return 1;
            }
        }
        return func_ov002_0228d788(self, self->owner);
    case 0x14d3:
    case 0x1538:
        if (prev && prev->count == 1 &&
            (u8)((u16)(int)func_ov002_0223dda4((struct node *)prev, 0) >> 8) <= 10u) {
            int pair = func_ov002_0223dda4((struct node *)prev, 0);
            side = (u8)pair;
            slot = (u8)((u16)pair >> 8);
            if (mask & (1u << (slot + (side) * 16))) {
                func_ov002_0223dbd0(self, side, slot); return 1;
            }
        }
        if ((self->category == 18 || self->category == 19) && data_ov002_022cd314.side[0] == 1 - self->owner) {
            if (mask & (1u << (data_ov002_022cd314.slot[0] + (data_ov002_022cd314.side[0]) * 16))) {
                func_ov002_0223dbd0(self, data_ov002_022cd314.side[0], data_ov002_022cd314.slot[0]); return 1;
            }
        }
        /* fall through */
    case 0x1694:
    case 0x172a:
    case 0x178e:
        slot = func_ov002_0228c754(self->owner, mask, func_ov002_0228d944);
        if (slot >= 0) { func_ov002_0223dbd0(self, self->owner, slot); return 1; }
        slot = func_ov002_0228c474(1 - self->owner, mask, 1, 0);
        if (slot >= 0) { func_ov002_0223dbd0(self, 1 - self->owner, slot); return 1; }
        break;
    case 0x158e:
    case 0x18f0:
        slot = func_ov002_0228c754(1 - self->owner, mask, func_ov002_0228da88);
        if (slot >= 0) { func_ov002_0223dbd0(self, 1 - self->owner, slot); return 1; }
        break;
    case 0x16a2:
        slot = func_ov002_0228c754(self->owner, mask, func_ov002_0228dc98);
        if (slot >= 0) { func_ov002_0223dbd0(self, self->owner, slot); return 1; }
        break;
    }
    return func_ov002_0228d788(self, 1 - (self->owner ^ self->reverse));
}
