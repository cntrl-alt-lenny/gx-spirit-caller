/* func_02046a1c: guard on global pointer gDwcControl; then build a
 * stack out-param via func_02046a5c and tail-call func_02046658 with
 * (out, a5c_result). sp3 routing.
 *
 *     ldr r0,=gDwcControl; ldr r0,[r0]; cmp r0,#0
 *     moveq r0,#0; return            ; if(!*daec) return 0
 *     add r0,sp,#0 ; bl func_02046a5c ; r = a5c(&out)
 *     mov r1,r0 ; ldr r0,[sp]         ; arg0=out, arg1=r
 *     bl func_02046658 ; return       ; tail call */

extern void *gDwcControl;      /* tested for NULL only */
extern int   func_02046a5c(void **out);
extern int   func_02046658(void *arr, int count);

int func_02046a1c(void) {
    void *out;
    if (gDwcControl == 0) return 0;
    {
        int r = func_02046a5c(&out);
        return func_02046658(out, r);
    }
}
