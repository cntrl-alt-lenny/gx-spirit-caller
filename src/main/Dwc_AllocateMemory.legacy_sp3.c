/* Dwc_AllocateMemory: indirect-call thunk via single-global pointer (C-24 recipe).
 *
 *     push  {lr}
 *     sub   sp, sp, #0x4
 *     ldr   r3, .L_020454ec       ; r3 = &gDwcAllocFunc
 *     mov   r2, #0x20
 *     ldr   r3, [r3, #0x0]        ; r3 = *gDwcAllocFunc (= callback)
 *     blx   r3
 *     add   sp, sp, #0x4
 *     pop   {pc}
 */

typedef void *(*fn_t)(int x, int y, int z);
extern fn_t gDwcAllocFunc;

void *Dwc_AllocateMemory(int arg0, int arg1) {
    return gDwcAllocFunc(arg0, arg1, 0x20);
}
