typedef unsigned short u16;
struct S021e7918 { u16 id; u16 b0:1; u16 bits1_5:5; u16 spare:6; u16 mode:2; u16 top:2; u16 pad4:6; u16 serial:9; u16 top4:1; };
struct Slot { unsigned int id:13; unsigned int flag:1; unsigned int pad:8; unsigned int serial:8; unsigned int high:2; };
extern char data_ov002_022cf16c[];
extern char data_ov002_022cf1a0[];
extern char data_ov002_022cf1a4[];
extern int func_0202de9c(int unused0);
extern int func_0202df78(int a, int b);
extern int func_0202e864(int id);
extern int func_0202ed90(int a0);
extern int func_0202f050(int x);
/* Original consumes r0 although the existing C definition discards it. */
extern int func_ov002_021b3014(int arg0, int arg1, int arg2);
extern int func_ov002_021b90a8(int arg0, int arg1);
extern int func_ov002_021b9ecc(int player, int idx);
extern int func_ov002_021ba104(int a, int b, int c);
extern int func_ov002_021c1a2c(int player, int idx, int id);
extern int func_ov002_021c8470(int a, int b);
/* Original supplies fewer arguments than the existing four-argument thunk. */
extern int func_ov002_021c84e0();
extern int func_ov002_021c8950(int player, int slot, int exclude);
extern int func_ov002_021c93cc(int a, int b, int bit);
extern int func_ov002_021e7918(struct S021e7918 *self, int a, int b);
int func_ov002_021e797c(struct S021e7918 *self, int player, int idx) {
    int stride = (player & 1) * 0x868;
    char *base = data_ov002_022cf16c + stride + 0x30;
    int offset = idx * 20;
    int id = ((struct Slot *)(base + offset))->id;
    unsigned int source = self->bits1_5;
    int type;
    int card;
    int arg = source <= 10 ? *(u16 *)(data_ov002_022cf1a0 + (self->b0 & 1) * 0x868 + source * 20) : 0;
    type = func_ov002_021c8950(player, idx, arg);
    if (idx >= 5) return 0;
    if (((struct Slot *)(base + offset))->id == 0) return 0;
    if (*(u16 *)(data_ov002_022cf1a4 + stride + offset) == 0) return 0;
    card = func_ov002_021b9ecc(player, idx);
    switch (self->id) {
    case 0x1231: case 0x1514:
        return player == self->b0 ? 1 : -1;
    case 0x1318:
        return player == self->b0 ? 1 : 0;
    case 0x1322: case 0x1466: case 0x169a: case 0x1877:
        if (self->b0 != player) { if (func_ov002_021c1a2c(player, idx, self->id) != 0) return 1; } return -1;
    case 0x18d1:
        return self->b0 != player ? 1 : 0;
    case 0xfee:
        if (card != 0x10bc) return 0;
        if (self->b0 != player) return -1;
        return func_ov002_021b3014(player, idx, 0xfee) != 0 ? -1 : 1;
    case 0x10e3:
        if (func_0202df78(card, 0xfe4) != 0 || card == 0xfe5) return 1; return 0;
    case 0x1232: return card == 0x1114;
    case 0x12d3: return card == 0x1296;
    case 0x1467:
        switch (card) {
        case 0xfc9: case 0x129e: case 0x142d:
            return 1;
        default:
            return 0;
        }
    case 0x1496: return card == 0x1414;
    case 0x150a:
        if (self->mode == 1) return func_ov002_021c8470(player, idx) < 0x514; return 1;
    case 0x159e: return func_ov002_021c8470(player, idx) <= 1000;
    case 0x16cc: return func_0202e864(card);
    case 0x1759: return func_ov002_021c84e0(player, idx) == 1;
    case 0x17a0:
        if (self->b0 != player) return 0;
        if (func_ov002_021b90a8(player, idx) == 0) return 0;
        return func_ov002_021c84e0(player, idx) <= 3;
    case 0x17fa:
        if (func_ov002_021c84e0(player, idx) > 6) return 0;
        return func_0202de9c(id) == 3;
    case 0x17fb:
        if (func_ov002_021c84e0(player, idx) > 6) return 0;
        return func_0202de9c(id) == 2;
    case 0x18d0:
        switch (card) {
        case 0x185a: case 0x18b8: case 0x18b9:
            return self->b0 != player ? -1 : 1;
        default:
            return 0;
        }
    case 0x1909: return card == 0x18a9;
    case 0x1980:
        if (type == 15) { if (func_ov002_021c8470(player, idx) <= 0x5dc) return 1; } return 0;
    case 0x1989: return func_ov002_021ba104(player, idx, 0x18f9);
    case 0x19b0: return card == 0x194e;
    case 0x19d8:
        switch (card) {
        case 0x1757: case 0x191d:
            return 1;
        default:
            return 0;
        }
    case 0x1a69:
        if (func_0202ed90(card) == 0) return 0; return self->b0 != player ? -1 : 1;
    case 0x1a9e: return func_0202ed90(card);
    case 0x1aba: case 0x1abc: return func_0202f050(card);
    case 0x1b1c:
        if (type != 15) return 0; return func_ov002_021c93cc(player, idx, 1);
    case 0x15b0:
        if (func_ov002_021e7918(self, player, idx) == 0) return 0;
        if (card != 0x1580) return -(card == 0x15d8);
        return self->b0 != player ? -1 : 1;
    case 0x15b3:
        if (func_ov002_021e7918(self, player, idx) == 0) return 0;
        if (card != 0x1580 && card != 0x15b0) return -(card == 0x15d8);
        return self->b0 != player ? -1 : 1;
    case 0x15ce: case 0x15cf:
        if (func_ov002_021e7918(self, player, idx) == 0) return 0;
        if (card != 0x15cd) return -(card == 0x15d8);
        return self->b0 != player ? -1 : 1;
    case 0x15d1:
        if (func_ov002_021e7918(self, player, idx) == 0) return 0;
        if (card != 0x15d0) return -(card == 0x15d8);
        return self->b0 != player ? -1 : 1;
    case 0x15d3:
        if (func_ov002_021e7918(self, player, idx) == 0) return 0;
        if (card != 0x15d2) return -(card == 0x15d8);
        return self->b0 != player ? -1 : 1;
    case 0x15d5:
        if (func_ov002_021e7918(self, player, idx) == 0) return 0;
        if (card != 0x15d4) return -(card == 0x15d8);
        return self->b0 != player ? -1 : 1;
    case 0x15d6:
        if (func_ov002_021e7918(self, player, idx) == 0) return 0;
        if (card != 0x15d7) return -(card == 0x15d8);
        return self->b0 != player ? -1 : 1;
    case 0x15d7:
        if (func_ov002_021e7918(self, player, idx) == 0) return 0;
        if (card != 0x15d6) return -(card == 0x15d8);
        return self->b0 != player ? -1 : 1;
    case 0x1620:
        if (func_ov002_021e7918(self, player, idx) == 0) return 0;
        if (card != 0x160a) return -(card == 0x15d8); return 1;
    case 0x1917:
        if (func_ov002_021e7918(self, player, idx) == 0) return 0;
        if (card != 0x190b) return -(card == 0x15d8);
        return self->b0 != player ? -1 : 1;
    case 0x1693:
        if (((struct Slot *)(data_ov002_022cf16c + stride + 0x30 + offset))->serial * 2 + ((struct Slot *)(data_ov002_022cf16c + stride + 0x30 + offset))->flag == self->serial) return 0;
        if (func_ov002_021e7918(self, player, idx) == 0) return 0;
        return self->b0 != player ? -1 : 1;
    case 0x1825:
        if (((struct Slot *)(data_ov002_022cf16c + stride + 0x30 + offset))->serial * 2 + ((struct Slot *)(data_ov002_022cf16c + stride + 0x30 + offset))->flag == self->serial) return 0;
        if (type != 7) return 0;
        if (func_ov002_021e7918(self, player, idx) == 0) return 0;
        return self->b0 != player ? -1 : 1;
    case 0x1916:
        if (func_ov002_021e7918(self, player, idx) == 0) return 0;
        if (card != 0x1915) return -(card == 0x15d8);
        return self->b0 != player ? -1 : 1;
    case 0x194b:
        if (func_ov002_021e7918(self, player, idx) == 0) return 0;
        if (card != 0x1947) return -(card == 0x15d8);
        return self->b0 != player ? -1 : 1;
    case 0x10d7: case 0x10d8: return type == 10;
    case 0x10eb: case 0x12c6: return type == 7;
    case 0x10de: case 0x14ed: return type == 17;
    case 0x10ec: return type == 9;
    case 0x10ee: return type == 14;
    case 0x10e2: return type == 19;
    case 0x10d3: case 0x1392: case 0x13f6: case 0x149f: case 0x150c: case 0x193a: return type == 15;
    case 0x10e9: return type == 18;
    case 0x10e1: return type == 1;
    case 0x10ed: return type == 16;
    case 0x10dc: return type == 13;
    case 0x10e5: return type == 12;
    case 0x10e8: return type == 2;
    case 0x10da: return type == 11;
    case 0x10d5: return type == 3;
    case 0x130d: case 0x130e: return type != 7;
    case 0x10ea: return func_ov002_021c93cc(player, idx, 5);
    case 0x10db: return func_ov002_021c93cc(player, idx, 3);
    case 0x1234: case 0x12ee: return func_ov002_021c93cc(player, idx, 4);
    case 0x10d9: case 0x1242: return func_ov002_021c93cc(player, idx, 1);
    case 0x12ef: return func_ov002_021c93cc(player, idx, 6);
    case 0x10d4: return func_ov002_021c93cc(player, idx, 2);
    case 0x1286: case 0x1366: case 0x1370: case 0x15e6: case 0x1880: case 0x1881: case 0x19bd: case 0x19d7: case 0x1a18: return -1;
    default: return 1;
    }
}
