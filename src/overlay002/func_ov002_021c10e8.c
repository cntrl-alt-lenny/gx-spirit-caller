extern unsigned char data_ov002_022cf16c[];
extern unsigned char data_ov002_022cf1a6[];
extern unsigned char data_ov002_022cf1ac[];
typedef struct Effect { unsigned short id; unsigned short type:4; unsigned short unused:12; unsigned short value; unsigned short next; } Effect;
extern Effect data_ov002_022d0650[];
extern unsigned int func_0202b878(int id);
extern unsigned int func_0202b890(int id);
extern int func_0202f9e8(int x);
extern int func_ov002_021b9ecc(int player, int idx);
extern int func_ov002_021bb068(int id);
extern int func_ov002_021bb264(int a0, int a1, int a2);
extern int func_ov002_021c1ad0(int self, int idx);
extern int func_ov002_021c1e20(int a, int b, int c);
extern int func_ov002_021c93cc(int a, int b, int bit);
typedef struct Card { unsigned int id:13; unsigned int side:1; unsigned int rest:18; } Card;
typedef struct Entry {
    Card card;
    unsigned int unk4;
    unsigned short active;
    unsigned short link;
    int owner;
    unsigned int flags;
} Entry;
typedef struct Player { char pad[48]; Entry cards[5]; char tail[2004]; } Player;
int func_ov002_021c10e8(int self, int idx, int mode) {
    int off = (self & 1) * 0x868;
    int slot = idx * 20;
    int result = ((Card *)(data_ov002_022cf16c + off + 0x30 + slot))->side;
    int original = result;
    int mask = func_ov002_021c1ad0(self, idx);
    int link;
    Effect *e;
    int id;

    if (func_ov002_021bb264(0x1632, self, mask)) return result;
    result ^= *(unsigned int *)(data_ov002_022cf1ac + off + slot) & 1;
    link = *(unsigned short *)(data_ov002_022cf1a6 + off + slot);
    while (link) {
        e = &data_ov002_022d0650[link];
        id = e->id;
        link = e->next;
        switch (e->type) {
        case 1:
            if (mode) break;
        case 5:
            if (func_0202f9e8(id) == 1) {
                if (func_ov002_021bb068(0x148e)) break;
                if (func_ov002_021bb068(0x14da)) break;
            }
            switch (id) {
            case 0x11cf: case 0x1227: case 0x12c3: case 0x12d1:
            case 0x12e2: case 0x12fc: case 0x1322: case 0x13ab:
            case 0x13b0: case 0x13ea: case 0x142a: case 0x1430:
            case 0x143a: case 0x1466: case 0x14b8: case 0x14cd: case 0x14ce:
            case 0x1581: case 0x169a: case 0x17e0: case 0x1877:
            case 0x18b5: case 0x18bf: case 0x18c0: case 0x18c1:
            case 0x18c2: case 0x18c6: case 0x195d: case 0x19c0:
            case 0x1b41: case 0x1b42: case 0x1b43:
                result = e->value & 1; break;
            case 0x1857: result = original; break;
            case 0x1925: result = 1 - (e->value & 1); break;
            }
            break;
        case 10: {
            int player; short index;
            unsigned char *p;
            if (mode) break;
            index = (unsigned char)((unsigned short)id >> 8);
            slot = index * 20;
            player = id & 255;
            p = data_ov002_022cf16c + (player & 1) * 0x868;
            if (((Card *)(p + 0x30 + slot))->id && *(unsigned short *)(p + slot + 0x38) && !((*(unsigned int *)(p + slot + 0x40) >> 6) & 1)) {
                if ((mask & ((self != player) + 1)) > 0) {
                    if (func_0202b878(((Card *)(p + 0x30 + slot))->id) != 0x17) break;
                }
                switch (((Card *)(p + 0x30 + slot))->id) {
                case 0x1322: case 0x1466: case 0x169a: case 0x1877:
                    original = player; result = player; break;
                case 0x13ea:
                    original = *(int *)(p + slot + 0x3c); result = original; break;
                }
            }
            break;
        }
        case 6: case 7: {
            int player; int index;
            if (mode) break;
            player = id & 255;
            index = (unsigned char)((unsigned short)id >> 8);
            if (((Player *)data_ov002_022cf16c)[player & 1].cards[index].card.id && ((Player *)data_ov002_022cf16c)[player & 1].cards[index].active && !((((Player *)data_ov002_022cf16c)[player & 1].cards[index].flags >> 6) & 1)) {
                switch (func_ov002_021b9ecc(player, index)) {
                case 0x18bf: case 0x18c0: case 0x18c1: case 0x18c2:
                    if (func_ov002_021c93cc(self, idx, func_0202b890(func_ov002_021b9ecc(player, index)))) {
                        original = e->value & 1; result = original;
                    }
                    break;
                case 0x1a9c:
                    if (!func_ov002_021c1e20(self, idx, self != player)) { original = player; result = player; }
                    break;
                }
            }
            break;
        }
        }
    }
    return result;
}
