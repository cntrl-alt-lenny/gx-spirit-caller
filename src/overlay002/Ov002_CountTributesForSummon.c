extern int Ov002_CountActiveCards(int id);
extern int func_02031838(int x);
extern unsigned int Card_GetAttribute(int id);
extern int Ov002_GetSlotLinkKind(int player, int slot, int sourcePlayer, int sourceSlot);
extern int Ov002_CanTributeForSummon(int a0, int a1, int a2);
extern int Ov002_CountsAsTwoTributes(int self, int id, int player, int slot);
extern int Ov002_GetSlotAttack(int a, int b);
extern int Ov002_SlotHasAttribute(int a, int b, int bit);
extern char data_ov002_022cf16c[];
struct Slot { unsigned int id : 13; };

int Ov002_CountTributesForSummon(int self, int id, int check)
{
    int player, slot, i, valid;
    int sum = 0;
    char *own, *p, *row, *q, *r;
    if (Ov002_CountActiveCards(0x13f2) > 0) return 0;
    own = data_ov002_022cf16c + (self & 1) * 0x868;
    for (player = 0; player < 2; player++) {
        row = data_ov002_022cf16c + (player & 1) * 0x868;
        p = row + 0x30;
        for (slot = 0; slot < 5; slot++, p += 0x14, row += 0x14) {
            unsigned int flags;
            if (((struct Slot *)p)->id == 0) continue;
            flags = *(unsigned int *)(row + 0x40);
            if (((flags >> 1) | (flags >> 2)) & 1) continue;
            if (!Ov002_CanTributeForSummon(self, player, slot)) continue;
            valid = 1;
            switch (id) {
            case 0x164a: case 0x164b: case 0x164c:
            case 0x164d: case 0x164e: case 0x164f:
                if (check) {
                    valid = 0;
                    i = 5;
                    q = own + 0x94;
                    r = own + 0x64;
                    for (; i < 10; q += 0x14, r += 0x14, i++) {
                        if (func_02031838(id) == ((struct Slot *)q)->id && *(unsigned short *)(r + 0x38)) {
                            if (Ov002_GetSlotLinkKind(player, slot, self, i) == 0) valid = 1;
                        }
                    }
                }
                break;
            case 0x194c:
                if ((player == self || *(unsigned short *)(row + 0x38)) && Ov002_GetSlotAttack(player, slot) >= 2000) valid = 1;
                else valid = 0;
                break;
            case 0x1a40:
                if ((player == self || *(unsigned short *)(row + 0x38)) && Ov002_SlotHasAttribute(player, slot, Card_GetAttribute(id))) valid = 1;
                else valid = 0;
                break;
            }
            if (valid) sum += Ov002_CountsAsTwoTributes(self, id, player, slot) + 1;
        }
    }
    return sum;
}


