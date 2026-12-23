/* func_ov002_022b35dc: conditional field rotation. Use explicit
 * `0x100 - (sign_bit << 7)` so mwcc emits the lsl + rsb chain instead
 * of folding `(prev<0)?0x80:0x100` into two direct constants.
 */

typedef struct {
    char         _pad0[0xc];
    int          f_c;
    int          f_10;
    int          f_14;
    char         _pad1[0x4];
    int          f_1c;
    int          f_20;
} state_ov002_022b3720_t;

void func_ov002_022b35dc(state_ov002_022b3720_t *p, int b, int c) {
    int prev = p->f_c;
    if (prev != b) {
        int sign = (prev < 0) ? 1 : 0;
        p->f_1c = 0x100 - (sign << 7);
        p->f_c = b;
    }
    p->f_14 = p->f_10;
    p->f_10 = c;
    p->f_20 = 0x100;
}
