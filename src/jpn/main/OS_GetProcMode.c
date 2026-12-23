/* OS_GetProcMode: read CPSR processor mode (low 5 bits). Sibling of
 * OS_DisableIrq's mrs/msr family — mrs is privileged, no C equivalent.
 */

asm void OS_GetProcMode(void) {
    nofralloc
    mrs     r0, cpsr
    and     r0, r0, #0x1f
    bx      lr
}
