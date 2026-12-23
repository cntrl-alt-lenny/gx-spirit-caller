/* CAMPAIGN-PREP candidate for func_0226b174 (ov002, class A) — brief 494.
 * UNVERIFIED: built-free swarm draft. The campaign drops this into src/,
 * runs ninja + objdiff, and tweaks per the risk note if <100%.
 *   recipe:     u16-zext tail-call shim (cast-in-call), selector immediate
 *   risk:       Two-cast shift scheduling (arg2 lsl first) may reorder; same shape as 0226b0d0/0226b274
 *   confidence: high
 */
/* func_ov002_0226b174: forward (arg1,arg2) as zero-extended u16 payload to the
 * command sink func_ov002_0226acf8 with kind 0x11. Pure tail-call shim. */
typedef unsigned short u16;
extern void func_ov002_0226acf8(int arg0, int arg1, unsigned short arg2, unsigned short arg3);
void func_ov002_0226b174(int arg0, int arg1, int arg2) {
    func_ov002_0226acf8(arg0, 0x11, (u16)arg1, (u16)arg2);
}
