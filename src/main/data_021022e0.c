/* data_021022e0 (128 bytes = 32x 4-byte slots, 4-aligned):
 * function-pointer dispatch table for G3dDrawInternal_Loop_'s object handler
 * loop (src/main/G3dDrawInternal_Loop_.s; the table and its `Handler_02084dc0`
 * signature are confirmed by relocs.txt/symbols.txt). G3dDrawInternal_Loop_ reads a
 * tag byte, indexes `data_021022e0[tag & 0x1f]` (32 slots) and calls it as
 * `(obj, tag & 0xe0)`. Real bytes: 14 populated pointer slots followed
 * by 18 all-zero slots. Consumer: src/main/G3dDrawInternal_Loop_.s:12
 * (`ldr r6, _LIT0`, _LIT0 = data_021022e0); relocs.txt
 * `from:0x02084e08 kind:load to:0x021022e0 module:main`.
 *
 * Populated slots (relocs.txt from:0x021022e0+4*n kind:load to:<target>):
 *   0  NNSi_G3dFuncSbc_NOP   1  NNSi_G3dFuncSbc_RET   2  NNSi_G3dFuncSbc_NODE
 *   3  NNSi_G3dFuncSbc_MTX   4  NNSi_G3dFuncSbc_MAT   5  NNSi_G3dFuncSbc_SHP
 *   6  func_02083dd8   7  NNSi_G3dFuncSbc_BB   8  NNSi_G3dFuncSbc_BBY
 *   9  NNSi_G3dFuncSbc_NODEMIX  10  NNSi_G3dFuncSbc_CALLDL  11  NNSi_G3dFuncSbc_POSSCALE
 *  12  NNSi_G3dFuncSbc_ENVMAP  13  NNSi_G3dFuncSbc_PRJMAP
 * Slots 14-31 (offsets +0x38-+0x7c): real ROM bytes are all-zero.
 *
 * Slots 7 (NNSi_G3dFuncSbc_BB) and 8 (NNSi_G3dFuncSbc_BBY) are the two twin
 * GX-transform handlers analyzed in data_02102254.c / data_0210229c.c /
 * data_02102280.c / data_0210228c.c / data_021022c8.c / data_021022d4.c
 * this same wave.
 *
 * MODE-C REMINDER (per the dossier and confirmed against
 * config/eur/arm9/delinks.txt line 4, `.data` spans
 * 0x020c3bc0-0x02102c60, so this whole symbol is inside .data): this
 * MUST ship as a plain, non-const, non-static array. A `static const`
 * (or any `const`) array of function pointers here would place it in
 * .rodata and silently break the link against the real (non-const)
 * .data placement -- there is no `static`/`const` anywhere below.
 * Target functions are extern-declared with a generic `(void)`
 * signature (matching the existing src/main/data_021021d0.c jump-table
 * precedent) rather than each target's real, differently-shaped
 * prototype -- cast to Handler_02084dc0 at the point of use, same as
 * that precedent's `(void *)func_X` casts.
 *
 * CROSS-REGION: USA/JPN symbols.txt both list a `data_021022e0` at
 * this SAME absolute address, but with genuinely different raw content
 * -- leading word 0xffffffff then zero words, not a pointer table (see
 * data_02102280.c's cross-region note for the paired USA/JPN
 * data_02102280 divergence at this same neighborhood). Moot for build
 * safety: this unprefixed src/main/ TU is EUR-only by
 * tools/configure.py's region-scoping rule.
 */

typedef void (*Handler_02084dc0)(void *obj, int hi);

extern void NNSi_G3dFuncSbc_NOP(void *arg0);
extern void NNSi_G3dFuncSbc_RET(void *self);
extern void NNSi_G3dFuncSbc_NODE(void *o);
extern void NNSi_G3dFuncSbc_MTX(void *o);
extern void NNSi_G3dFuncSbc_MAT(void *o, int arg);
extern void NNSi_G3dFuncSbc_SHP(void *c, int unused);
extern void func_02083dd8(void *c, int mode);
extern void NNSi_G3dFuncSbc_BB(void *ctx, int mode);
extern void NNSi_G3dFuncSbc_BBY(void *o, int mode);
extern void NNSi_G3dFuncSbc_NODEMIX(void *ctx);
extern void NNSi_G3dFuncSbc_CALLDL(void *c);
extern void NNSi_G3dFuncSbc_POSSCALE(void *o, int flag);
extern void NNSi_G3dFuncSbc_ENVMAP(void *c);
extern void NNSi_G3dFuncSbc_PRJMAP(void *c);

Handler_02084dc0 data_021022e0[32] = {
    (Handler_02084dc0)NNSi_G3dFuncSbc_NOP,
    (Handler_02084dc0)NNSi_G3dFuncSbc_RET,
    (Handler_02084dc0)NNSi_G3dFuncSbc_NODE,
    (Handler_02084dc0)NNSi_G3dFuncSbc_MTX,
    (Handler_02084dc0)NNSi_G3dFuncSbc_MAT,
    (Handler_02084dc0)NNSi_G3dFuncSbc_SHP,
    (Handler_02084dc0)func_02083dd8,
    (Handler_02084dc0)NNSi_G3dFuncSbc_BB,
    (Handler_02084dc0)NNSi_G3dFuncSbc_BBY,
    (Handler_02084dc0)NNSi_G3dFuncSbc_NODEMIX,
    (Handler_02084dc0)NNSi_G3dFuncSbc_CALLDL,
    (Handler_02084dc0)NNSi_G3dFuncSbc_POSSCALE,
    (Handler_02084dc0)NNSi_G3dFuncSbc_ENVMAP,
    (Handler_02084dc0)NNSi_G3dFuncSbc_PRJMAP,
    /* slots 14-31 (indices 14..31, offsets +0x38-+0x7c): real ROM
     * bytes are all-zero here. C zero-fills the remaining 18 elements
     * of this 32-element array automatically from a 14-entry
     * initializer list -- left implicit rather than hand-typed to
     * guarantee the byte pattern matches. */
};
