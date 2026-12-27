typedef struct {
    char _pad_8[0x8];
    int f_8;
    char _pad_18[0x18 - 0x8 - 4];
    int f_18;
} state_8_18_t;

void NNS_G3dTexSetTexKey(state_8_18_t *p, int a, int b) {
    if (a != 0) {
        p->f_8 = a;
    }
    if (b != 0) {
        p->f_18 = b;
    }
}
