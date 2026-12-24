typedef struct {
    unsigned short f0;
    unsigned short flag0 : 1;
    unsigned short field : 5;
    unsigned short : 10;
} Card021c1e44;
typedef struct { unsigned int id : 13; unsigned int : 19; } Slot;
extern char data_ov002_022cf16c[];
extern char data_ov002_022cf1a4[];
extern int func_ov002_021c1e44(Card021c1e44 *, int, int);
extern int Ov002_GetSlotType(int player, int slot);
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_GetSlotCardId(int, int);
extern int Ov002_IsNormalMonsterInSlot(int, int);
extern int Ov002_SlotHasAttribute(int, int, int);
extern int Card_IsToken(int);
extern int Card_IsDestinyHero(int);
int func_ov002_021ec82c(Card021c1e44 *self, int player, int idx) {
    int side;
    int off;
    char *row;
    if (player != self->flag0) return 0;
    if (idx >= 5) return 0;
    side = (player & 1) * 0x868;
    off = idx * 20;
    row = data_ov002_022cf16c + side + 0x30;
    if (((Slot *)(row + off))->id == 0) return 0;
    if (*(unsigned short *)(data_ov002_022cf1a4 + side + off) == 0) return 0;
    if (func_ov002_021c1e44(self, player, idx) != 0) return 0;
    switch (self->f0) {
    case 0x12cf:
    case 0x153d:
    case 0x15ae:
        return 1;
    case 0x1409:
        return Ov002_GetSlotType(player, idx) == 7;
    case 0x14df:
        if (Ov002_GetSlotType(player, idx) == 1 &&
            Ov002_GetSlotLevel(player, idx) >= 5) return 1;
        return 0;
    case 0x143f:
    case 0x16a3:
        switch (Ov002_GetSlotCardId(player, idx)) {
        case 0x1532:
        case 0x161e:
        case 0x1656:
        case 0x1685:
        case 0x1686:
            return 1;
        }
        break;
    case 0x17ab:
        if (Ov002_IsNormalMonsterInSlot(player, idx) != 0 &&
            Card_IsToken(((Slot *)(row + off))->id) == 0 &&
            Ov002_GetSlotLevel(player, idx) == 2) return 1;
        return 0;
    case 0x17ac:
        if (Ov002_IsNormalMonsterInSlot(player, idx) != 0 &&
            Card_IsToken(((Slot *)(row + off))->id) == 0 &&
            Ov002_GetSlotLevel(player, idx) == 1) return 1;
        return 0;
    case 0x17f9:
        return Ov002_SlotHasAttribute(player, idx, 3);
    case 0x1882:
        return Ov002_GetSlotType(player, idx) == 11;
    case 0x18cd:
        switch (Ov002_GetSlotCardId(player, idx)) {
        case 0x185a:
        case 0x18b8:
        case 0x18b9:
            return 1;
        }
        break;
    case 0x18d6:
        return Ov002_GetSlotCardId(player, idx) == 0x18b7;
    case 0x1a60:
        return Card_IsDestinyHero(Ov002_GetSlotCardId(player, idx));
    }
    return 0;
}

