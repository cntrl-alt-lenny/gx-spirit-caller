/* Vram_DisableSubObjExtPaletteBanks: C-41 — MMIO bit-clear + tail-call to data-dispatcher.
 *
 * Orig shape (40 B, 7 ARM insns + 3 pool words):
 *
 *     ldr   r2, .L_pool_0              ; r2 = 0x04001000 (DISPCNT MMIO)
 *     ldr   ip, .L_pool_1              ; ip = &disableBankForX_ (helper ptr)
 *     ldr   r1, [r2]                   ; r1 = *MMIO
 *     ldr   r0, .L_pool_2              ; r0 = &gVramBankState_SubObjExtPltt (helper arg)
 *     bic   r1, r1, #0x80000000        ; clear bit 31 (BG3 enable bit)
 *     str   r1, [r2]                   ; write back
 *     bx    ip                         ; tail-call helper(arg)
 *     .word 0x04001000
 *     .word disableBankForX_
 *     .word gVramBankState_SubObjExtPltt
 *
 * Brief 235 C-41 recipe — natural `*MMIO &= ~MASK; return helper(arg);`
 * form. mwcc 2.0/sp1p5 emits the orig pattern directly:
 *
 *   - The MMIO read-modify-write through `volatile` produces
 *     `ldr/bic/str`.
 *   - The trailing `return helper(arg)` with externally-pointed
 *     helper + data symbols TCO's into `bx ip` (tail call via
 *     indirect register).
 *
 * Four picks share this shape, varying only the bit-mask (0x80000000
 * or 0x40000000), helper symbol, and data symbol:
 *
 *   - 0208cc18: bic #0x80000000, helper disableBankForX_, data 021a631c
 *   - 0208cc40: bic #0x40000000, helper disableBankForX_, data 021a631a
 *   - GX_ResetBankForSubOBJExtPltt: bic #0x80000000, helper resetBankForX_, data 021a631c
 *   - GX_ResetBankForSubBGExtPltt: bic #0x40000000, helper resetBankForX_, data 021a631a
 *
 * Pool word 0x04001000 = DISPCNT (DS NDS9 display control register).
 *
 * Brief 235 piloted the broader 0x04001xxx pool corpus and found
 * this is a coherent shape-family with one recipe. Other broader
 * picks (MMIO conditional dispatch, switch-tables, multi-step
 * read/write) are heterogeneous and need per-pick recipes.
 *
 * Routing: plain `.c` (mwcc 2.0/sp1p5).
 */

#define DISPCNT (*(volatile unsigned int *)0x04001000)

extern unsigned int disableBankForX_(unsigned short *arg);
extern unsigned short gVramBankState_SubObjExtPltt[];

int Vram_DisableSubObjExtPaletteBanks(void) {
    DISPCNT &= ~0x80000000;
    return disableBankForX_(gVramBankState_SubObjExtPltt);
}
