extern char data_ov002_022cf0cc[];
extern int Ov002_GetSlotCardId(int self, int arg1);
extern void func_ov002_021b1e40(int self, int arg1, int a2, int a3, int a4);

void Ov002_RecordSlotAttack(int self, int arg1) {
    unsigned int *p = (unsigned int *)(data_ov002_022cf0cc + (self & 1) * 0x868 + arg1 * 20);
    *p |= 0x200000;
    *p |= 1 << (((*p >> 22) & 1) ? 0x17 : 0x16);
    switch (Ov002_GetSlotCardId(self, arg1)) {
    case 0x186c:
    case 0x18a6:
    case 0x19c1:
    case 0x1a4e:
        func_ov002_021b1e40(self, arg1, 1, Ov002_GetSlotCardId(self, arg1), 0);
        break;
    }
}
