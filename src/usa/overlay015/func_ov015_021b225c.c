/* func_ov015_021b225c: family f83d4ff8 sibling of ov010_021b225c (same
 * address, overlapping overlay). Identical shape, same cross-overlay
 * global + helper.
 */

extern char data_ov015_021b5c2c[];
extern void Fill32(int value, void *dst, int len);
extern void func_ov005_021aa3d0(void *self);

void func_ov015_021b225c(int *self) {
    Fill32(0, data_ov015_021b5c2c, 0xa4);
    func_ov005_021aa3d0(self);
    *self = 0;
}
