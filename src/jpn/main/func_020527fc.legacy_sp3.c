extern int Dwc_GetLocalPlayerId(void);
extern int func_02052870(int a0, void *a1, int a2);

unsigned int func_020527fc(unsigned int mask, void *a, int b) {
    unsigned char i;
    unsigned int bit;

    for (i = 0; i < 32; i++) {
        bit = (i != 0) ? (1 << i) : 1;
        if ((mask & bit) && i != Dwc_GetLocalPlayerId()) {
            if (func_02052870(i, a, b) == 0) {
                mask &= ~bit;
            }
        }
    }
    return mask;
}
