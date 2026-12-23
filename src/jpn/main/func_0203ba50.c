/* func_0203ba50: dual conditional byte-clear. Uses signed int locals so
 * mwcc emits `lt` (signed less than) rather than `lo` (unsigned).
 */

typedef struct {
    char          _pad0[0xae];
    unsigned char f_ae;
    unsigned char f_af;
} state_0203baa0_t;

extern unsigned char data_0219d8c8[];

void func_0203ba50(state_0203baa0_t *p) {
    int i = p->f_ae;
    if (i < 0xff) data_0219d8c8[i] = 0;
    i = p->f_af;
    if (i < 0xff) data_0219d8c8[i] = 0;
}
