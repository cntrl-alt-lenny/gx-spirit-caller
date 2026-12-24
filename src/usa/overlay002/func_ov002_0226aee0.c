/* func_ov002_0226aee0: u16-zext two-arg tail-call shim, selector 7.
 * Same shape as func_ov002_0226ae48 (selector 3);
 * func_ov002_0226aec4 (selector 7) has one zero-extended argument, here both are.
 * func_ov002_0226ac08(arg0, 7, (u16)arg1, (u16)arg2). */

typedef unsigned short u16;

extern void func_ov002_0226ac08(int arg0, int arg1, unsigned short arg2, unsigned short arg3);

void func_ov002_0226aee0(int arg0, int arg1, int arg2) {
    func_ov002_0226ac08(arg0, 7, (u16)arg1, (u16)arg2);
}
