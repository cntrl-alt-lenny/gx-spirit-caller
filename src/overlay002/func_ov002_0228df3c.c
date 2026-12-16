typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u32;
struct Self {
    u16 kind;
    u16 owner:1, slot:5, category:6, mode:2, reverse:1, rest:1;
    u16 pad4;
    u16 count:8, rest6:8;
};
struct node {
    u16 kind;
    u16 owner:1, rest:15;
    u16 pad4;
    u16 count:8, rest6:8;
    u16 arr8[5], f18;
};
struct Card {
    unsigned id:13, rest:19;
    u16 pad4, position;
    char pad8[8];
    unsigned flags;
};
struct Player {
    int points;
    char pad[44];
    struct Card cards[11];
    char tail[1884];
};
struct Battle {
    int attacker, defender;
    char pad[20];
    int attackSlot, defendSlot;
};
struct State {
    char pad[0xcec];
    int turn;
    char gap[8];
    unsigned phase;
};
struct Stats { int pad[5], attack, defence, rest[4]; };

extern struct Battle data_ov002_022cd3f4;
extern unsigned data_ov002_022cd524[];
extern struct Player data_ov002_022cf16c[];
extern struct State data_ov002_022d016c;
extern int func_0203058c(int a);
extern int func_ov002_021bac38(int arg0, int arg1);
extern int func_ov002_021bd5f4(int a, int b);
extern int func_ov002_021c8470(int a, int b);
extern int func_ov002_021c84a8(int a, int b);
extern void func_ov002_0223dcc0(struct Self *self, int side, int slot);
extern u16 func_ov002_0223de94(struct node *arg0, int arg1);
extern int func_ov002_022536e8(int player, int arg1, int arg2);
extern int func_ov002_022576d8(int arg0);
extern void func_ov002_0227b090(int arg, int a, int b);
extern int func_ov002_02280b74(int a, int player, int skip, int attack, int defense);
extern int func_ov002_02280df4(struct Self *self, int side, int skip, int flag);
extern int func_ov002_0228c584(int player, unsigned int mask, int attack, int defense);
extern int func_ov002_0228c700(int player, unsigned int mask, int filter);
/* The caller consumes the signed slot returned through the forwarding helper. */
extern int func_ov002_0228c81c(int a, int b, int c, int d, int e);
extern int func_ov002_0228c864(int arg0, unsigned int mask, int (*callback)(int, int));
extern int func_ov002_0228cdc0(int player, unsigned int mask, int flag);
extern int func_ov002_0228cf94(int a, unsigned int mask);
extern int func_ov002_0228d898(void *name, int arg1);
extern int func_ov002_0228d9ec(int player, int idx);
extern int func_ov002_0228da54(int player, int idx);
/* These scoring callbacks receive side and slot from func_ov002_0228c864. */
extern int func_ov002_0228db8c(int side, int slot);
extern int func_ov002_0228db98(int a0, int idx);
extern int func_ov002_0228dd84(int side, int slot);
extern int func_ov002_0228dda8(int arg0, int arg1);
extern int func_ov002_0228dde0(int a, int b);
extern int func_ov002_0228de04(int arg0, int arg1);

int func_ov002_0228df3c(struct Self *self, struct node *prev, int card)
{
    int side, slot, offset, i;
    unsigned mask = func_ov002_022576d8((int)self);
    if (!mask) return 1;
    data_ov002_022cd524[0] = self->owner ^ self->reverse;
    switch (card) {
    case 0x1103:
    case 0x1243:
    case 0x1330:
    case 0x14b2:
    case 0x14be:
    case 0x14eb:
    case 0x171a:
        if (data_ov002_022cd3f4.attacker == 1 - self->owner) {
            if (mask & (1u << (data_ov002_022cd3f4.attackSlot + (data_ov002_022cd3f4.attacker << 4)))) {
                func_ov002_0223dcc0(self, data_ov002_022cd3f4.attacker, data_ov002_022cd3f4.attackSlot);
                return 1;
            }
        } else {
            if (mask & (1u << (data_ov002_022cd3f4.defendSlot + (data_ov002_022cd3f4.defender << 4)))) {
                func_ov002_0223dcc0(self, data_ov002_022cd3f4.defender, data_ov002_022cd3f4.defendSlot);
                return 1;
            }
        }
        break;
    case 0x1362:
    case 0x1420:
        if (mask & (1u << (data_ov002_022cd3f4.defendSlot + (data_ov002_022cd3f4.defender << 4)))) {
            func_ov002_0223dcc0(self, self->owner, data_ov002_022cd3f4.defendSlot);
            return 1;
        }
        break;
    case 0x10d3:
    case 0x13e3:
    case 0x13e9:
    case 0x1842:
        side = self->owner;
        switch (self->kind) {
        case 0x1237:
            if (data_ov002_022cf16c[side & 1].points > data_ov002_022cf16c[(1 - side) & 1].points)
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
            if (data_ov002_022cd3f4.defender == side && (mask & (1u << (data_ov002_022cd3f4.defendSlot + (data_ov002_022cd3f4.defender << 4))))) {
                func_ov002_0223dcc0(self, side, data_ov002_022cd3f4.defendSlot);
                return 1;
            }
            break;
        case 0x1959:
            slot = func_ov002_0228c864(side, mask, func_ov002_021bd5f4);
            if (slot >= 0) {
                func_ov002_0223dcc0(self, side, slot);
                return 1;
            }
            break;
        }
        slot = func_ov002_02280df4(self, side, -1, 1);
        if (slot >= 0) {
            func_ov002_0223dcc0(self, side, slot);
            return 1;
        }
        side = 1 - side;
        slot = func_ov002_02280df4(self, side, -1, 1);
        if (slot >= 0) {
            func_ov002_0223dcc0(self, side, slot);
            return 1;
        }
        break;
    case 0x132d:
        if ((data_ov002_022d016c.turn != self->owner && data_ov002_022d016c.phase == 5) ||
            (data_ov002_022d016c.turn == self->owner && data_ov002_022d016c.phase <= 1)) {
            slot = func_ov002_021bac38(self->owner, 0x1539);
            if (slot >= 0) {
                func_ov002_0223dcc0(self, self->owner, slot);
                return 1;
            }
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
        slot = func_ov002_0228cdc0(1 - self->owner, mask, 1);
        if (slot >= 0) {
            func_ov002_0223dcc0(self, 1 - self->owner, slot);
            return 1;
        }
        slot = func_ov002_0228cf94(self->owner, mask);
        if (slot >= 0) {
            func_ov002_0223dcc0(self, self->owner, slot);
            return 1;
        }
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
        slot = func_ov002_0228cdc0(1 - self->owner, mask, 0);
        if (slot >= 0) {
            func_ov002_0223dcc0(self, 1 - self->owner, slot);
            return 1;
        }
        slot = func_ov002_0228cf94(self->owner, mask);
        if (slot >= 0) {
            func_ov002_0223dcc0(self, self->owner, slot);
            return 1;
        }
        break;
    case 0x1537:
        slot = func_ov002_0228c864(self->owner, mask, func_ov002_0228d9ec);
        if (slot >= 0) {
            func_ov002_0223dcc0(self, self->owner, slot);
            return 1;
        }
        break;
    case 0x175d:
        slot = func_ov002_0228c864(self->owner, mask, func_ov002_0228dde0);
        if (slot >= 0) {
            func_ov002_0223dcc0(self, self->owner, slot);
            return 1;
        }
        break;
    case 0x1690:
        if (data_ov002_022d016c.turn != self->owner && (mask & (1u << (self->slot + (self->owner << 4))))) {
            func_ov002_0223dcc0(self, self->owner, self->slot);
            return 1;
        }
        slot = func_ov002_0228c81c((int)self, self->owner, 1, 1, -1);
        if (slot >= 0) {
            func_ov002_0223dcc0(self, self->owner, slot);
            return 1;
        }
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
        slot = func_ov002_0228c81c((int)self, side, 1, 1, -1);
        if (slot < 0) {
            side = 1 - side;
            slot = func_ov002_0228c81c((int)self, side, -1, -1, -1);
        }
        if (slot >= 0) {
            func_ov002_0223dcc0(self, side, slot);
            return 1;
        }
        break;
    case 0x14b9:
    case 0x1612:
    case 0x1624:
    case 0x17fc:
    case 0x1893:
    case 0x1a0f:
    case 0x1a7c:
        side = self->owner;
        slot = func_ov002_0228c81c((int)self, side, 1, 1, -1);
        if (slot < 0) {
            side = 1 - side;
            slot = func_ov002_0228c81c((int)self, side, -1, -1, -1);
        }
        if (slot >= 0) {
            func_ov002_0223dcc0(self, side, slot);
            return 1;
        }
        break;
    case 0x1853:
    case 0x1945:
        slot = func_ov002_0228c81c((int)self, self->owner, 1, 0, -1);
        if (slot >= 0) {
            func_ov002_0223dcc0(self, self->owner, slot);
            return 1;
        }
        break;
    case 0x1669:
        slot = func_ov002_0228c700(self->owner, mask, -1);
        if (slot >= 0) {
            func_ov002_0223dcc0(self, self->owner, slot);
            return 1;
        }
        break;
    case 0x1889:
    {
        int i;
        unsigned filtered = 0;
        for (i = 0; i <= 10; i++) {
            if (mask & (1u << (i + (self->owner << 4)))) {
                if (((data_ov002_022cf16c[self->owner & 1].cards[i].flags >> 22) & 1) + ((data_ov002_022cf16c[self->owner & 1].cards[i].flags >> 23) & 1) &&
                    !func_0203058c(data_ov002_022cf16c[self->owner & 1].cards[i].id))
                    filtered |= 1u << (i + (self->owner << 4));
            }
        }
        slot = func_ov002_0228c584(self->owner, filtered, 1, 0);
        if (slot < 0) slot = func_ov002_0228c584(self->owner, mask, 1, 0);
        if (slot >= 0) {
            func_ov002_0223dcc0(self, self->owner, slot);
            return 1;
        }
        break;
    }
    case 0x12bb:
    case 0x1a0d:
    case 0x1b1e:
        slot = func_ov002_0228c864(1 - self->owner, mask, func_ov002_0228db8c);
        if (slot >= 0) {
            func_ov002_0223dcc0(self, 1 - self->owner, slot);
            return 1;
        }
        break;
    case 0x190e:
        slot = func_ov002_0228c864(self->owner, mask, func_ov002_0228de04);
        if (slot >= 0) {
            func_ov002_0223dcc0(self, self->owner, slot);
            return 1;
        }
        slot = func_ov002_0228c864(1 - self->owner, mask, func_ov002_0228de04);
        if (slot >= 0) {
            func_ov002_0223dcc0(self, 1 - self->owner, slot);
            return 1;
        }
        break;
    case 0x12f1:
    case 0x12f2:
    case 0x1329:
    case 0x132a:
    case 0x1492:
    case 0x16e3:
    case 0x192d:
    case 0x1a69:
        slot = data_ov002_022cd3f4.attacker == self->owner ? data_ov002_022cd3f4.attackSlot : data_ov002_022cd3f4.defendSlot;
        if (mask & (1u << (slot + (self->owner << 4)))) {
            func_ov002_0223dcc0(self, self->owner, slot);
            return 1;
        }
        return func_ov002_0228d898(self, self->owner);
    case 0x10e6:
    case 0x130a:
    case 0x1581:
    case 0x1909:
    case 0x1913:
    {
        int j;
        int best = 0;
        struct Stats stats;
        for (j = 0; j < 5; j++) {
            if (data_ov002_022cf16c[self->owner & 1].cards[j].id &&
                !data_ov002_022cf16c[self->owner & 1].cards[j].position &&
                best <= func_ov002_021c8470(self->owner, j))
                best = func_ov002_021c8470(self->owner, j);
        }
        if (!best)
            best = func_ov002_02280b74(self->owner, self->owner, -1, 1, 0);
        for (i = 0, offset = 0; i < 5; i++, offset += 0x14) {
            if (mask & (1u << (i + ((1 - self->owner) << 4)))) {
                func_ov002_0227b090(1 - self->owner, i, (int)&stats);
                if (!*(u16 *)((char *)&data_ov002_022cf16c[(1 - self->owner) & 1] + offset + 0x36)) {
                    if (stats.attack >= best && stats.defence < best) {
                        func_ov002_0223dcc0(self, 1 - self->owner, i);
                        return 1;
                    }
                } else if (stats.defence >= best && stats.attack < best) {
                    func_ov002_0223dcc0(self, 1 - self->owner, i);
                    return 1;
                }
            }
        }
        break;
    }
    case 0x13fe:
        if (data_ov002_022d016c.turn == self->owner)
            return func_ov002_0228d898(self, self->owner);
        break;
    case 0x1326:
    case 0x148d:
        return func_ov002_0228d898(self, self->owner);
    case 0x138d:
    case 0x1475:
        side = 1 - self->owner;
        slot = func_ov002_0228c81c((int)self, side, 1, 0, -1);
        if (slot < 0) {
            side = 1 - side;
            slot = func_ov002_0228c81c((int)self, side, 1, 0, -1);
        }
        if (slot >= 0) {
            func_ov002_0223dcc0(self, side, slot);
            return 1;
        }
        break;
    case 0x146b:
        slot = func_ov002_0228c81c((int)self, 1 - self->owner, -1, 1, -1);
        if (slot >= 0) {
            func_ov002_0223dcc0(self, 1 - self->owner, slot);
            return 1;
        }
        break;
    case 0x15b8:
        if (prev && prev->owner != self->owner) {
            int i;

            for (i = 0; i < prev->count; i++) {
                int pair = func_ov002_0223de94(prev, i);
                side = (u8)pair;
                slot = (u8)((u16)pair >> 8);
                if (side == self->owner && slot <= 4 && (mask & (1u << (slot + (side << 4))))) {
                    func_ov002_0223dcc0(self, side, slot);
                    return 1;
                }
            }
        }
        break;
    case 0x157a:
        slot = func_ov002_0228c864(self->owner, mask, func_ov002_0228dd84);
        if (slot >= 0) {
            func_ov002_0223dcc0(self, self->owner, slot);
            return 1;
        }
        break;
    case 0x188a:
        slot = func_ov002_0228c864(self->owner, mask, func_ov002_0228da54);
        if (slot >= 0) {
            func_ov002_0223dcc0(self, self->owner, slot);
            return 1;
        }
        break;
    case 0x1978:
    {
        for (i = 0; i < 5; i++) {
            if ((mask & (1u << (i + (self->owner << 4)))) &&
                func_ov002_022536e8(self->owner, self->kind, data_ov002_022cf16c[self->owner & 1].cards[i].id)) {
                func_ov002_0223dcc0(self, self->owner, i);
                return 1;
            }
        }
        break;
    }
    case 0x16ce:
    {
        for (i = 0; i < 5; i++) {
            if ((mask & (1u << (i + (self->owner << 4)))) &&
                data_ov002_022cd524[121 + i] > 1 && func_ov002_021c84a8(self->owner, i)) {
                func_ov002_0223dcc0(self, self->owner, i);
                return 1;
            }
        }
        break;
    }
    case 0x184b:
        if (prev && prev->count == 1) {
            int first = func_ov002_0223de94(prev, 0);
            if ((u8)((u16)first >> 8) <= 10u) {
                int pair = func_ov002_0223de94(prev, 0);
                side = (u8)pair;
                slot = (u8)((u16)pair >> 8);
                if (mask & (1u << (slot + (side << 4)))) {
                    func_ov002_0223dcc0(self, side, slot);
                    return 1;
                }
            }
        }
        return func_ov002_0228d898(self, self->owner);
    case 0x14d3:
    case 0x1538:
        if (prev && prev->count == 1) {
            int first = func_ov002_0223de94(prev, 0);
            if ((u8)((u16)first >> 8) <= 10u) {
                int pair = func_ov002_0223de94(prev, 0);
                side = (u8)pair;
                slot = (u8)((u16)pair >> 8);
                if (mask & (1u << (slot + (side << 4)))) {
                    func_ov002_0223dcc0(self, side, slot);
                    return 1;
                }
            }
        }
        if ((u16)(self->category + 0xffee) <= 1u && data_ov002_022cd3f4.attacker == 1 - self->owner &&
            (mask & (1u << (data_ov002_022cd3f4.attackSlot + (data_ov002_022cd3f4.attacker << 4))))) {
            func_ov002_0223dcc0(self, data_ov002_022cd3f4.attacker, data_ov002_022cd3f4.attackSlot);
            return 1;
        }
        /* fall through */
    case 0x1694:
    case 0x172a:
    case 0x178e:
        slot = func_ov002_0228c864(self->owner, mask, func_ov002_0228da54);
        if (slot >= 0) {
            func_ov002_0223dcc0(self, self->owner, slot);
            return 1;
        }
        slot = func_ov002_0228c584(1 - self->owner, mask, 1, 0);
        if (slot >= 0) {
            func_ov002_0223dcc0(self, 1 - self->owner, slot);
            return 1;
        }
        break;
    case 0x158e:
    case 0x18f0:
        slot = func_ov002_0228c864(1 - self->owner, mask, func_ov002_0228db98);
        if (slot >= 0) {
            func_ov002_0223dcc0(self, 1 - self->owner, slot);
            return 1;
        }
        break;
    case 0x16a2:
        slot = func_ov002_0228c864(self->owner, mask, func_ov002_0228dda8);
        if (slot >= 0) {
            func_ov002_0223dcc0(self, self->owner, slot);
            return 1;
        }
        break;
    }
    return func_ov002_0228d898(self, 1 - (self->owner ^ self->reverse));
}
