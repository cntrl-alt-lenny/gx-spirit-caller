/* func_ov002_0226afd0: u16-zext two-arg tail-call shim, selector 7.
 * Same shape as af38 (mov r1,#7) but BOTH args zext'd (vs afb4's single).
 * func_ov002_0226acf8(arg0, 7, (u16)arg1, (u16)arg2). */

typedef unsigned short u16;

extern void func_ov002_0226acf8(int arg0, int arg1, unsigned short arg2, unsigned short arg3);

void func_ov002_0226afd0(int arg0, int arg1, int arg2) {
    func_ov002_0226acf8(arg0, 7, (u16)arg1, (u16)arg2);
}
