/* func_02005898: IRQ-bracketed VBlank-flag clear.
 * Disables VBlank IE bit, clears data_02103fcc[0x4], re-enables VBlank.
 *
 * 12 ARM instructions + 2 pool words, 0x3c bytes.
 *
 * Pool quirk: REG_IE address (0x04000210) appears TWICE in the pool,
 * not deduped — mwcc's pool manager keeps two copies because the two
 * uses span a register-lifetime boundary (r0 and r1 separately).
 *
 * Semantic: ~"clear VBlank interrupt pending flag" — disable VBlank
 * IRQ delivery briefly, zero a 4-byte flag in a state struct, restore
 * IRQ. Classic NitroSDK OS_ClearIrqCheckFlag-shape pattern, but on a
 * distinct data struct (not OSi_IrqCheckBuf from #178).
 */

extern unsigned int func_02090574(unsigned int value);
extern char data_02103fcc[];

void func_02005898(void) {
    volatile unsigned int *reg_ie = (volatile unsigned int *)0x04000210;
    func_02090574(*reg_ie & ~1u);
    *(int *)(data_02103fcc + 0x4) = 0;
    func_02090574(*reg_ie | 1u);
}
