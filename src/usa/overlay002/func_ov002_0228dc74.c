/* func_ov002_0228dc74: family cc6d27cc — forward func_ov002_021b9dec's
 * result to func_ov002_02253600(self, 0x157a, result).
 */

extern int func_ov002_021b9dec(void *self, int);
extern int func_ov002_02253600(void *self, int b, int c);

int func_ov002_0228dc74(void *self, int arg1) {
    return func_ov002_02253600(self, 0x157a, func_ov002_021b9dec(self, arg1));
}
