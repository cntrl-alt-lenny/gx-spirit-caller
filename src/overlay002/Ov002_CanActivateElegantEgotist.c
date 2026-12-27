typedef unsigned short u16;

extern int Ov002_CountFaceUpCards(int a);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(void *effect, int arg1);
extern int Ov002_CountListableCards(int player, u16 card, int filter);
extern int data_ov002_022cf17c[];

int Ov002_CanActivateElegantEgotist(void *self, int arg1) {
    u16 field2 = *(u16 *)((char *)self + 2);
    int sub = (unsigned)(field2 << 20) >> 26;
    if (sub != 0x23) {
        if (Ov002_CountFaceUpCards(0xfe4) == 0) {
            return 0;
        }
    }
    if (Ov002_CanActivateSpecialSummonWithFreeZone(self, arg1) == 0) {
        return 0;
    }
    u16 field2b = *(u16 *)((char *)self + 2);
    int bit0 = (unsigned)(field2b << 31) >> 31;
    if (*(int *)((char *)data_ov002_022cf17c + (bit0 & 1) * 0x868) == 0) {
        if (Ov002_CountListableCards(bit0, *(u16 *)self, 0) == 0) {
            return 0;
        }
    }
    return 1;
}
