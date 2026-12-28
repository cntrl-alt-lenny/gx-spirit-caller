/* DwcAp_StepErrorCleanup: stmfd-only prologue + helper-chain + ternary tail.
 *
 *     stmfd sp!, {lr}; sub sp, sp, #4
 *     mov r0, #1; bl DwcAp_GetWorkBlock(1)
 *     add r0, r0, #0xa
 *     bl DwcAp_AdvanceShutdown(h1+10)
 *     cmp r0, #1; moveq r0, #0x12; movne r0, #0x11
 *     pop
 */
extern void *DwcAp_GetWorkBlock(int sel);
extern int DwcAp_AdvanceShutdown(unsigned char *p);

int DwcAp_StepErrorCleanup(void) {
    int r = DwcAp_AdvanceShutdown((unsigned char *)DwcAp_GetWorkBlock(1) + 0xa);
    return (r == 1) ? 0x12 : 0x11;
}
