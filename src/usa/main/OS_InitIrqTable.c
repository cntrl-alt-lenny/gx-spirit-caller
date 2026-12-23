/* OS_InitIrqTable: clear two adjacent fields of OSi_IrqCheckBuf.
 *
 * mwcc emits the two stores in reverse order of the source-level
 * assignments (the `[r0,#0x4]` store comes before the `[r0,#0x0]`
 * store) — RHS of the comma expression is materialised first.
 */

typedef struct {
    int f_0;
    int f_4;
} osi_irq_check_buf_t;

extern osi_irq_check_buf_t OSi_IrqCheckBuf;

void OS_InitIrqTable(void) {
    OSi_IrqCheckBuf.f_4 = 0, OSi_IrqCheckBuf.f_0 = 0;
}
