typedef signed int s32;
extern char data_ov002_022d008c[];
int func_ov002_021babc8(s32, s32, s32);
int func_ov002_021c2e44(s32, s32);
int func_ov002_021de390(s32, s32, s32, s32);

s32 func_ov002_022563f4(void) {
    s32 a, j, i;
    for (i = 0; i < 2; i++) {
        a = *(s32 *)(data_ov002_022d008c + 0xcec) ^ i;
        for (j = 0; j <= 4; j++) {
            if (func_ov002_021babc8(a, j, 0x1645) != 0) {
                if (func_ov002_021c2e44(a, 0xfb7) == 0 ||
                    func_ov002_021c2e44(a, 0xfb8) == 0 ||
                    func_ov002_021c2e44(a, 0xfb9) == 0 ||
                    func_ov002_021c2e44(a, 0xfba) == 0 ||
                    func_ov002_021c2e44(a, 0xfbb) == 0) {
                    func_ov002_021de390(a, j, 0, 0);
                    return 1;
                }
            }
        }
    }
    return 0;
}
