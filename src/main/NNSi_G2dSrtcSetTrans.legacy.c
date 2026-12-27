typedef struct {
    int field0;
    char pad1[0xc - 4];
    unsigned short field0xc;
    unsigned short field0xe;
    char pad2[0x12 - 0xe - 2];
    unsigned short field12;
} T_0207f914;

void NNSi_G2dSrtcSetTrans(T_0207f914 *state, unsigned short x, unsigned short y) {
    if (state->field0 == 1) {
        state->field12 |= 8;
        state->field0xc = x;
        state->field0xe = y;
    }
}
