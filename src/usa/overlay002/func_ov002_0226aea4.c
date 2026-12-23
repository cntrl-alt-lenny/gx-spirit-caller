/* func_ov002_0226aea4: u16-zext two-arg tail-call shim, selector 6.
 * Same shape as af38 (mov r1,#6). func_ov002_0226ac08(r0,sel,u16 a,u16 b). */

typedef unsigned short u16;

extern void func_ov002_0226ac08(int arg0, int arg1, unsigned short arg2, unsigned short arg3);

void func_ov002_0226aea4(int arg0, int arg1, int arg2) {
    func_ov002_0226ac08(arg0, 6, (u16)arg1, (u16)arg2);
}
