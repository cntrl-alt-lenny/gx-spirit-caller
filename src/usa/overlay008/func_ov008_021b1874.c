typedef struct {
    unsigned int a, b;
    unsigned char pad8[0x14];
    struct { unsigned int low8:8; unsigned int:24; };
    unsigned char pad20[4];
    struct { unsigned int:17; unsigned int mid4:4; unsigned int:11; };
} state_t;
extern void func_02001cec(state_t *p, int a, int b);
extern void func_0200506c(int a0, char *a1, int a2, int a3, int a4, int a5);
extern char *func_0202c3f8(int idx);
extern char *func_0208de24(void);
extern int *func_0208e0e4(void);
extern void func_02094410(int, void *, int);
extern void func_0209445c(int *src, int *dst, unsigned int count);
extern int data_02102bb0[];
extern int *data_ov008_021b25ec;
void func_ov008_021b1874(void) {
    unsigned short tiles[3][32];
    char *base;
    int n;
    int i, j;
    unsigned short tile;
    base = func_0208de24();
    func_02094410(0, base + 0x220, 0x1800);
    func_02001cec((state_t *)data_02102bb0, 0x40, 3);
    func_0200506c((int)data_02102bb0, func_0202c3f8(data_ov008_021b25ec[4]), (int)(base + 0x220), 5, 6, 12);
    n = 0;
    data_ov008_021b25ec[6] = (data_02102bb0[2] + 6) & ~7;
    if (data_ov008_021b25ec[6] <= data_ov008_021b25ec[7])
        n = ((data_ov008_021b25ec[7] - data_ov008_021b25ec[6]) / 8) / 2;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 32; j++) {
            if (j < n) tile = 0;
            else tile = 0x11 + i * 0x40 + (j - n);
            tiles[i][j] = tile;
        }
    }
    func_0209445c((int *)tiles, func_0208e0e4(), 0xc0);
    data_ov008_021b25ec[8] = 0;
}

