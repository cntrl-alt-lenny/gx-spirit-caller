extern char gOv002_Duel_SlotFlags[];
extern int Ov002_GetSlotCardId(int player, int slot);
extern void Ov002_AppendSlotEffect(int player, int slot, int kindAndParameter, int pair, int value);

void Ov002_RecordSlotAttack(int self, int arg1) {
    unsigned int *p = (unsigned int *)(gOv002_Duel_SlotFlags + (self & 1) * 0x868 + arg1 * 20);
    *p |= 0x200000;
    *p |= 1 << (((*p >> 22) & 1) ? 0x17 : 0x16);
    switch (Ov002_GetSlotCardId(self, arg1)) {
    case 0x186c:
    case 0x18a6:
    case 0x19c1:
    case 0x1a4e:
        Ov002_AppendSlotEffect(self, arg1, 1, Ov002_GetSlotCardId(self, arg1), 0);
        break;
    }
}
