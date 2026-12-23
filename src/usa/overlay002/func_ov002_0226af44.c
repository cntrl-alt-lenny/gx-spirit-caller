/* func_ov002_0226af44: u16-zext two-arg tail-call shim, selector 0xa.
 * Same shape as af38 (mov r1,#0xa).
 * func_ov002_0226ac08(arg0, 0xa, (u16)arg1, (u16)arg2). */

typedef unsigned short u16;

extern void func_ov002_0226ac08(int arg0, int arg1, unsigned short arg2, unsigned short arg3);

void func_ov002_0226af44(int arg0, int arg1, int arg2) {
    func_ov002_0226ac08(arg0, 0xa, (u16)arg1, (u16)arg2);
}
