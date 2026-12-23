/* func_ov023_021b2180: init a resource via func_0202ada4, notify two
 * subsystems with a bitfield extracted from data_02104e6c.field_4
 * (func_0202adc8 takes it; func_0202c01c's own body ignores its
 * argument, but the call site recomputes the same value right before
 * calling it -- pass it explicitly to reproduce that), clear a small
 * buffer via func_02094500, then arm it via func_ov005_021acf10.
 * Always returns 1.
 */

extern void func_0202ada4(void *a0);
extern void func_0202adc8(int mode);
extern void func_0202c01c(int unused);
extern void func_02094500(void *p, int z, int n);
extern int func_ov005_021acf10(void *a, int b);

extern char data_ov023_021b22a8[];
extern struct {
    char _pad4[4];
    unsigned int mode : 3;
} data_02104e6c;
extern char data_021058a9[];

int func_ov023_021b2180(void) {
    func_0202ada4(data_ov023_021b22a8);
    func_0202adc8(data_02104e6c.mode);
    func_0202c01c(data_02104e6c.mode);
    func_02094500(data_021058a9, 0, 0x14);
    func_ov005_021acf10(data_021058a9, 4);
    return 1;
}
