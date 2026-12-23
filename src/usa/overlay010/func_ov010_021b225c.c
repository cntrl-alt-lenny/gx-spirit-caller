/* func_ov010_021b225c: family f83d4ff8 — zero a 0xa4-byte global via
 * Fill32, run a reset helper on self, then clear self's first word.
 */

extern char data_ov010_021b8b2c[];
extern void Fill32(int value, void *dst, int len);
extern void func_ov005_021aa3d0(void *self);

void func_ov010_021b225c(int *self) {
    Fill32(0, data_ov010_021b8b2c, 0xa4);
    func_ov005_021aa3d0(self);
    *self = 0;
}
