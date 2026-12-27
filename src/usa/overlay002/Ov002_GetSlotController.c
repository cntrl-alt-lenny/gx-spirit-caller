extern unsigned char data_ov002_022cf08c[];
extern unsigned char data_ov002_022cf0c6[];
extern unsigned char data_ov002_022cf0cc[];
typedef struct Effect { unsigned short id; unsigned short type:4; unsigned short unused:12; unsigned short value; unsigned short next; } Effect;
extern Effect data_ov002_022d0570[];
extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetAttribute(int id);
extern int Card_GetFlipKind(int id);
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountActiveCardsExceptSides(int a0, int a1, int a2);
extern int Ov002_GetSpellImmunityMask(int self, int idx);
extern int Ov002_IsUnaffectedByTrap(int a, int b, int c);
extern int Ov002_SlotHasAttribute(int a, int b, int bit);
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
int Ov002_GetSlotController(int self, int idx, int mode) {
    int off = (self & 1) * 0x868;
    int slot = idx * 20;
    int result = ((Card *)(data_ov002_022cf08c + off + 0x30 + slot))->side;
    int original = result;
    int mask = Ov002_GetSpellImmunityMask(self, idx);
    int link;
    Effect *e;
    int id;

    if (Ov002_CountActiveCardsExceptSides(0x1632, self, mask)) return result;
    result ^= *(unsigned int *)(data_ov002_022cf0cc + off + slot) & 1;
    link = *(unsigned short *)(data_ov002_022cf0c6 + off + slot);
    while (link) {
        e = &data_ov002_022d0570[link];
        id = e->id;
        link = e->next;
        switch (e->type) {
        case 1:
            if (mode) break;
        case 5:
            if (Card_GetFlipKind(id) == 1) {
                if (Ov002_CountActiveCards(0x148e)) break;
                if (Ov002_CountActiveCards(0x14da)) break;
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
            p = data_ov002_022cf08c + (player & 1) * 0x868;
            if (((Card *)(p + 0x30 + slot))->id && *(unsigned short *)(p + slot + 0x38) && !((*(unsigned int *)(p + slot + 0x40) >> 6) & 1)) {
                if ((mask & ((self != player) + 1)) > 0) {
                    if (Card_GetType(((Card *)(p + 0x30 + slot))->id) != 0x17) break;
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
            if (((Player *)data_ov002_022cf08c)[player & 1].cards[index].card.id && ((Player *)data_ov002_022cf08c)[player & 1].cards[index].active && !((((Player *)data_ov002_022cf08c)[player & 1].cards[index].flags >> 6) & 1)) {
                switch (Ov002_GetSlotCardId(player, index)) {
                case 0x18bf: case 0x18c0: case 0x18c1: case 0x18c2:
                    if (Ov002_SlotHasAttribute(self, idx, Card_GetAttribute(Ov002_GetSlotCardId(player, index)))) {
                        original = e->value & 1; result = original;
                    }
                    break;
                case 0x1a9c:
                    if (!Ov002_IsUnaffectedByTrap(self, idx, self != player)) { original = player; result = player; }
                    break;
                }
            }
            break;
        }
        }
    }
    return result;
}
