/* func_020338f4: for each of obj->count bit-indices not equal to
 * Dwc_GetLocalPlayerId()'s current value and set in the a1 bitmask, run the
 * per-index gate func_02052b50; if it passes, run func_02046964 — a
 * miss there just clears the bit and keeps scanning, but a HIT there
 * bails out the whole function immediately returning 0. Otherwise
 * (loop exhausted) tail-calls the 3-arg forward function. */
typedef struct Obj02033944 {
    char         pad_e98[0xe98];
    unsigned int count;  /* +0xe98 */
} Obj02033944;

extern int Dwc_GetLocalPlayerId(void);
extern int func_02052b50(int a);
extern int func_02046964(int a);
extern int func_02052900(int a, int b, int c);

int func_020338f4(Obj02033944 *obj, int a1, int a2, int a3) {
    int i;
    for (i = 0; i < obj->count; i++) {
        if (i == Dwc_GetLocalPlayerId()) {
            continue;
        }
        if (!(a1 & (1 << i))) {
            continue;
        }
        if (func_02052b50((unsigned char)i) != 0) {
            continue;
        }
        if (func_02046964(i & 0xff) == 0) {
            a1 &= ~(1 << i);
            continue;
        }
        return 0;
    }
    return func_02052900(a1, a2, a3);
}
