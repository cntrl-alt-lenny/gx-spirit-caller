/* func_020684b4: leaf two-field setter. Store int arg at +0x8,
 * store halfword arg at +0xc. */

typedef struct {
    char           _pad[0x8];
    int            f_8;        /* +0x08 */
    unsigned short f_c;        /* +0x0c */
} obj_020684b4_t;

void func_020684b4(obj_020684b4_t *p, int a, unsigned short b) {
    p->f_8 = a;
    p->f_c = b;
}
