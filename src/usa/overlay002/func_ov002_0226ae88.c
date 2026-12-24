/* func_ov002_0226ae88: single u16-zext tail-call shim, selector 5.
 *   mov r1,r1,lsl#16 ; mov r3,r1,lsr#16 ; mov r1,#5 ; mov r2,#0 ; bx ip
 * Only one value arg; it lands in callee arg d (r3), with arg c (r2)=0:
 *   func_ov002_0226ac08(arg0, 5, 0, (u16)arg1).
 * Zero-arg emitted last (after the selector), as in func_ov002_0226b114. */

typedef unsigned short u16;

extern void func_ov002_0226ac08(int arg0, int arg1, unsigned short arg2, unsigned short arg3);

void func_ov002_0226ae88(int arg0, int arg1) {
    func_ov002_0226ac08(arg0, 5, 0, (u16)arg1);
}
