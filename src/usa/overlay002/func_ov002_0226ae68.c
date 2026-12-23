/* func_ov002_0226ae68: u16-zext two-arg tail-call shim, selector 4.
 * Identical shape to af38; only the selector constant differs (mov r1,#4).
 * Callee func_ov002_0226ac08(int r0, int sel, u16 a, u16 b) per acf8.s. */

typedef unsigned short u16;

extern void func_ov002_0226ac08(int arg0, int arg1, unsigned short arg2, unsigned short arg3);

void func_ov002_0226ae68(int arg0, int arg1, int arg2) {
    func_ov002_0226ac08(arg0, 4, (u16)arg1, (u16)arg2);
}
