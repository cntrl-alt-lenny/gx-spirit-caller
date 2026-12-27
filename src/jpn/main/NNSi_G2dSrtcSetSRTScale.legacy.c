typedef struct {
    int field0;
    int field4;
    int field8;
    char pad[0x12 - 0xc];
    unsigned short field12;
} T_0207f8d8;

void NNSi_G2dSrtcSetSRTScale(T_0207f8d8 *state, int scaleX, int scaleY) {
    if (state->field0 == 1) {
        state->field12 |= 2;
        state->field4 = scaleX;
        state->field8 = scaleY;
    }
}
