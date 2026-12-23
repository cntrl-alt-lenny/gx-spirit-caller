/* func_0202e1e0: first non-trivial hard-tier match — two-condition
 * guard with a delegated call. Real control flow, not a forwarder.
 *
 * Disassembly (build/eur/asm/_dsd_gap@main_*.s):
 *
 * 9 ARM instructions, 0x24 bytes.
 *
 * The conditional-execution predicate `movlt / ldmltia` encodes the second return point: if the LT
 * flag is set after the cmp, both the register assignment and the return happen atomically.
 *
 * Semantics: gate on (x != 0) AND (delegated_check < 8). Looks like
 * an "in-range active X" predicate — x is an index/handle, and
 * func_0202b83c probably normalizes it or reads a count field.
 *
 * Codegen iteration: the natural `if (x == 0) return 0;` C form
 * compiled `moveq r0, #0; ldmeqia` (conditional-exec fold) instead
 * of baserom's explicit `beq` + trailing `mov r0, #0; ldmia` at a
 * shared zero-return label. Switching the zero-path to a `goto` with
 * the label at function-tail forced mwcc to emit the branch-and-
 * fallthrough shape that matches baserom bytes.
 */

extern int func_0202b83c(int x);

int func_0202e1e0(int x) {
    if (x == 0) goto zero;
    if (func_0202b83c(x) < 8) return 1;
zero:
    return 0;
}
