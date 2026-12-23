/* func_0201174c: null check + table lookup with 4-byte stride at index (2*(i-1)+1)*2.
 *
 * A `data_020b4ae0[i - 1].field1` struct-member rewrite was TRIED and REVERTED: mwcc folded the
 * constant +2 field offset into the pool literal itself (`data_020b4ae0+2`) instead of emitting the
 * separate `add r1, r0, #1` the original object code uses, landing one instruction (2 words) short and
 * re-matching at only 27.3%. Kept in pointer-cast/short-index form, which reproduces the original
 * bytes exactly. C does not require this TU's extern declaration to agree with the real struct-typed
 * definition in data_020b4ae0.c — only the linker-visible symbol + byte layout matter, and those are
 * unchanged.
 */

extern unsigned short data_020b4ae0[];

unsigned int func_0201174c(int i) {
    if (i == 0) return 0;
    return data_020b4ae0[(i - 1) * 2 + 1];
}
