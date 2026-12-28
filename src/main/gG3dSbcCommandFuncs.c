/* gG3dSbcCommandFuncs (128 bytes = 32x 4-byte slots, 4-aligned):
 * function-pointer dispatch table for G3dDrawInternal_Loop_'s object handler
 * loop (src/main/G3dDrawInternal_Loop_.s; the table and its `Handler_02084dc0`
 * signature are confirmed by relocs.txt/symbols.txt). G3dDrawInternal_Loop_ reads a
 * tag byte, indexes `gG3dSbcCommandFuncs[tag & 0x1f]` (32 slots) and calls it as
 * `(obj, tag & 0xe0)`. Real bytes: 14 populated pointer slots followed
 * by 18 all-zero slots. Consumer: src/main/G3dDrawInternal_Loop_.s:12
 * (`ldr r6, _LIT0`, _LIT0 = gG3dSbcCommandFuncs); relocs.txt
 * `from:0x02084e08 kind:load to:0x021022e0 module:main`.
 *
 * Populated slots (relocs.txt from:0x021022e0+4*n kind:load to:<target>):
 *   0  NNSi_G3dFuncSbc_NOP   1  NNSi_G3dFuncSbc_RET   2  NNSi_G3dFuncSbc_NODE
 *   3  NNSi_G3dFuncSbc_MTX   4  NNSi_G3dFuncSbc_MAT   5  NNSi_G3dFuncSbc_SHP
 *   6  G3d_RunNodeTransformCommand   7  NNSi_G3dFuncSbc_BB   8  NNSi_G3dFuncSbc_BBY
 *   9  NNSi_G3dFuncSbc_NODEMIX  10  NNSi_G3dFuncSbc_CALLDL  11  NNSi_G3dFuncSbc_POSSCALE
 *  12  NNSi_G3dFuncSbc_ENVMAP  13  NNSi_G3dFuncSbc_PRJMAP
 * Slots 14-31 (offsets +0x38-+0x7c): real ROM bytes are all-zero.
 *
 * Slots 7 (NNSi_G3dFuncSbc_BB) and 8 (NNSi_G3dFuncSbc_BBY) are the two twin
 * GX-transform handlers analyzed in gG3dBillboardCommands_PopAndMode.c / gG3dBbyPopAndModeParams.c /
 * gG3dBillboardPosition.c / gG3dBillboardScale.c / gG3dBillboardYCommands_Position.c / gG3dBbyScale.c
 * this same wave.
 *
 * MODE-C REMINDER (per the dossier and confirmed against
 * config/eur/arm9/delinks.txt line 4, `.data` spans
 * 0x020c3bc0-0x02102c60, so this whole symbol is inside .data): this
 * MUST ship as a plain, non-const, non-static array. A `static const`
 * (or any `const`) array of function pointers here would place it in
 * .rodata and silently break the link against the real (non-const)
 * .data placement -- there is no `static`/`const` anywhere below.
 * The functions are declared with their own types and cast to
 * Handler_02084dc0 in the table.
 *
 * CROSS-REGION: USA/JPN symbols.txt both list a `gG3dSbcCommandFuncs` at
 * this SAME absolute address, but with genuinely different raw content
 * -- leading word 0xffffffff then zero words, not a pointer table (see
 * gG3dBillboardPosition.c's cross-region note for the paired USA/JPN
 * gG3dBillboardPosition divergence at this same neighborhood). Moot for build
 * safety: this unprefixed src/main/ TU is EUR-only by
 * tools/configure.py's region-scoping rule.
 */

typedef void (*Handler_02084dc0)(void *obj, int hi);

struct G3dRenderState;          /* game/library_objects.h */
struct G3dRenderState;
extern void NNSi_G3dFuncSbc_NOP(struct G3dRenderState *state);
extern void NNSi_G3dFuncSbc_RET(struct G3dRenderState *state);
extern void NNSi_G3dFuncSbc_NODE(struct G3dRenderState *state);
extern void NNSi_G3dFuncSbc_MTX(struct G3dRenderState *state);
extern void NNSi_G3dFuncSbc_MAT(struct G3dRenderState *state, int arg);
extern void NNSi_G3dFuncSbc_SHP(struct G3dRenderState *state, int unused);
extern void G3d_RunNodeTransformCommand(struct G3dRenderState *state, int mode);
extern void NNSi_G3dFuncSbc_BB(struct G3dRenderState *state, int mode);
extern void NNSi_G3dFuncSbc_BBY(struct G3dRenderState *state, int mode);
extern void NNSi_G3dFuncSbc_NODEMIX(struct G3dRenderState *state);
extern void NNSi_G3dFuncSbc_CALLDL(struct G3dRenderState *state);
extern void NNSi_G3dFuncSbc_POSSCALE(struct G3dRenderState *state, int flag);
extern void NNSi_G3dFuncSbc_ENVMAP(struct G3dRenderState *state);
extern void NNSi_G3dFuncSbc_PRJMAP(struct G3dRenderState *state);

Handler_02084dc0 gG3dSbcCommandFuncs[32] = {
    (Handler_02084dc0)NNSi_G3dFuncSbc_NOP,
    (Handler_02084dc0)NNSi_G3dFuncSbc_RET,
    (Handler_02084dc0)NNSi_G3dFuncSbc_NODE,
    (Handler_02084dc0)NNSi_G3dFuncSbc_MTX,
    (Handler_02084dc0)NNSi_G3dFuncSbc_MAT,
    (Handler_02084dc0)NNSi_G3dFuncSbc_SHP,
    (Handler_02084dc0)G3d_RunNodeTransformCommand,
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
