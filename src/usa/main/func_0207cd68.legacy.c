/* func_0207cd68: threshold ladder (class B) returning 0/1/2/3 by unsigned
 * thresholds of func_0207cda8(). cmp/movcs/bcs cascade == if/else-if with
 * UNSIGNED compares (>=). Style A epilogue with sub-sp, push {lr} ->
 * `.legacy.c` (mwcc 1.2/sp2p3). Default 0 then conditional moves. */

extern unsigned int func_0207cda8(void);

int func_0207cd68(void) {
    unsigned int v = func_0207cda8();
    int r = 0;
    if (v >= 0x1c) {
        r = 3;
    } else if (v >= 0x16) {
        r = 2;
    } else if (v >= 0x10) {
        r = 1;
    }
    return r;
}
