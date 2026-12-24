typedef signed int s32;
extern char data_ov002_022d016c[];
int Ov002_IsCardActiveAt(s32, s32, s32);
int Ov002_CountInGrave(s32, s32);
int Ov002_DestroySlotByCardId(s32, s32, s32, s32);

s32 func_ov002_022564dc(void) {
    s32 a, j, i;
    for (i = 0; i < 2; i++) {
        a = *(s32 *)(data_ov002_022d016c + 0xcec) ^ i;
        for (j = 0; j <= 4; j++) {
            if (Ov002_IsCardActiveAt(a, j, 0x1645) != 0) {
                if (Ov002_CountInGrave(a, 0xfb7) == 0 ||
                    Ov002_CountInGrave(a, 0xfb8) == 0 ||
                    Ov002_CountInGrave(a, 0xfb9) == 0 ||
                    Ov002_CountInGrave(a, 0xfba) == 0 ||
                    Ov002_CountInGrave(a, 0xfbb) == 0) {
                    Ov002_DestroySlotByCardId(a, j, 0, 0);
                    return 1;
                }
            }
        }
    }
    return 0;
}
