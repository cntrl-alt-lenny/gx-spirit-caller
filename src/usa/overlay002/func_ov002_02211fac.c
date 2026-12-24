extern struct { char _pad[0xcec]; int f_cec; } data_ov002_022d008c;
extern int func_ov002_02257564(void *a, int b, int c);
extern void Ov002_FlipCardByEffect(void *a, int b, int c, int d);

int func_ov002_02211fac(void *a) {
    int i;
    int x;
    int j;
    for (i = 0; i < 2; i++) {
        x = data_ov002_022d008c.f_cec ^ i;
        for (j = 0; j <= 10; j++) {
            if (func_ov002_02257564(a, x, j)) {
                Ov002_FlipCardByEffect(a, x, j, 1);
            }
        }
    }
    return 0;
}
