extern int func_ov011_021ca094(void);
extern void func_ov011_021cc5c4(int idx, int a1, int a2, int a3, void *p5);
void func_ov011_021cc664(int a, int b) {
    int pos[2];
    int start = ((a * 0xa8) >> 8) + 0x38;
    int end;
    int count;
    int rem;
    int i;
    int y;
    if (b >= a) a = b;
    end = ((a * 0xa8) >> 8) + 0x38;
    count = (end - start) >> 3;
    rem = (end - start) & 7;
    y = func_ov011_021ca094();
    for (i = 0; i < count; i++) {
        pos[0] = (start + i * 8) << 12;
        pos[1] = y + 0x8000U;
        func_ov011_021cc5c4(6, 7, 0, 16, pos);
    }
    if (rem != 0) {
        pos[0] = (start + count * 8) << 12;
        pos[1] = y + 0x8000;
        func_ov011_021cc5c4(6, rem - 1, 0, 16, pos);
    }
    pos[0] = (end - 3) << 12;
    pos[1] = y;
    func_ov011_021cc5c4(5, -1, 0, 16, pos);
    pos[0] = (start - 3) << 12;
    pos[1] = y;
    func_ov011_021cc5c4(0, -1, 0, 16, pos);
}
