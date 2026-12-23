/* func_02081f74: zero a 0x54-byte struct via Fill32, then store
 * arg1 to f_4 and three globals to f_c / f_14 / f_1c. sp3 signature.
 */

extern void Fill32(int v, void *dst, int size);
extern int data_021020d4;
extern int data_021020d0;
extern int data_021020cc;

typedef struct {
    char _pad0[0x4];
    int  f_4;
    char _pad8[0x4];
    int  f_c;
    char _pad10[0x4];
    int  f_14;
    char _pad18[0x4];
    int  f_1c;
    char _pad20[0x34];   /* total 0x54 */
} state_0208205c_t;

void func_02081f74(state_0208205c_t *p, int arg) {
    Fill32(0, p, 0x54);
    p->f_c = data_021020d4;
    p->f_14 = data_021020d0;
    p->f_1c = data_021020cc;
    p->f_4 = arg;
}
