/* 27 insns + 3 pool words = 0x6c bytes.
 *
 * **`mvn r1, r1, lsl r4` (single inline-shift instruction) for `~(1 <<
 * slot)`:** mwcc 1.2/sp2p3's inline-shift peephole. The C `~(1U <<
 * slot)` expression compiles to this. (mwcc 2.0 would emit
 * `bic r1, r2, r1, lsl r4` and skip the intermediate load — different
 * shape; same C source, peephole-driven divergence.)
 *
 * Companion ops: Likely a system-mode flag table (slots 0..31 each map to a subsystem on/off bit).
 */

extern int  OS_DisableIrq(void);
extern void OS_RestoreIrq(int mask);
extern int  data_021a81a8[];

void func_02096340(int slot, int value) {
    
    volatile int *block = (volatile int *)0x027ffc00;
    int mask = OS_DisableIrq();
    data_021a81a8[slot] = value;
    if (value != 0) {
        block[226] = block[226] | (1U << slot);   /* 226 * 4 = 0x388 */
    } else {
        block[226] = block[226] & ~(1U << slot);
    }
    OS_RestoreIrq(mask);
}
