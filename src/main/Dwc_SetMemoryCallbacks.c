/* Dwc_SetMemoryCallbacks: pair setter — write two args to two adjacent-ish globals.
 *
 *     ldr r3, .L_02045504    ; gDwcAllocFunc
 *     ldr r2, .L_02045508    ; gDwcFreeFunc
 *     str r0, [r3, #0x0]
 *     str r1, [r2, #0x0]
 *     bx  lr
 *
 * mwcc loads BOTH pool refs first, then stores — `&base[expr]` style would
 * fold to one pool. Two separate `&` globals is what produces this.
 */

extern int gDwcAllocFunc;
extern int gDwcFreeFunc;

void Dwc_SetMemoryCallbacks(int a, int b) {
    gDwcAllocFunc = a;
    gDwcFreeFunc = b;
}
