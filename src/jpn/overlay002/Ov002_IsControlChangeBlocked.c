extern char data_ov002_022cf0cc[];
extern char data_ov002_022cf0c4[];
extern int Ov002_GetSlotCardId(int player, int slot);
extern int func_02031710(int);
extern int Ov002_CountFaceUpMonstersOfAttribute(int player, int attr);

int Ov002_IsControlChangeBlocked(int self, int arg1) {
    int off = (self & 1) * 0x868;
    unsigned int a = *(unsigned int *)(data_ov002_022cf0cc + off + arg1 * 20);
    unsigned int b = *(unsigned short *)(data_ov002_022cf0c4 + off + arg1 * 20);
    if ((b & ~((a >> 6) & 1)) & ~(((a >> 1) | (a >> 2)) & 1)) {
        int r = Ov002_GetSlotCardId(self, arg1);
        if (func_02031710(r) != 0) {
            return 1;
        }
        if (r == 0x17e4 || r == 0x1826 || r == 0x1860) {
            if (Ov002_CountFaceUpMonstersOfAttribute(self, 3) != 0 || Ov002_CountFaceUpMonstersOfAttribute(1 - self, 3) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
