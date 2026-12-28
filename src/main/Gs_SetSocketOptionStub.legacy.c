/* Gs_SetSocketOptionStub: tail-call wrapper for Gs_CheckSocketResult(0, -1).
 *
 *     ldr ip, .L_02054c74
 *     mov r0, #0
 *     mvn r1, #0                          ; ← mvn, not sub r1, r0, #1
 *     bx  ip
 *  .L_02054c74: .word Gs_CheckSocketResult
 *
 * **C-15 routing**: mwcc 2.0 emits `sub r1, r0, #1` peephole;
 * legacy 1.2/sp2p3 emits `mvn r1, #0` directly. Flat thunk →
 * route through `.legacy.c` per C-15.
 */

extern int Gs_CheckSocketResult(int result, int fallback);

int Gs_SetSocketOptionStub(int unused0, int unused1, int unused2, void *unused3, int unused4) {
    return Gs_CheckSocketResult(0, -1);
}
