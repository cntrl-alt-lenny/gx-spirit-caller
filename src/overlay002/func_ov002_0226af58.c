/* CAMPAIGN-PREP candidate for func_0226af58 (ov002, class A) — brief 494.
 * UNVERIFIED: built-free swarm draft. The campaign drops this into src/,
 * runs ninja + objdiff, and tweaks per the risk note if <100%.
 *   recipe:     u16-zext tail-call shim, sel=4
 *   risk:       Same two-store ordering risk as af38; selector immediate must encode as mov #4.
 *   confidence: high
 */
/* func_ov002_0226af58: u16-zext two-arg tail-call shim, selector 4.
 * Identical shape to af38; only the selector constant differs (mov r1,#4).
 * Callee func_ov002_0226acf8(int r0, int sel, u16 a, u16 b) per acf8.s. */

typedef unsigned short u16;

extern void func_ov002_0226acf8(int arg0, int arg1, unsigned short arg2, unsigned short arg3);

void func_ov002_0226af58(int arg0, int arg1, int arg2) {
    func_ov002_0226acf8(arg0, 4, (u16)arg1, (u16)arg2);
}
