/*
 * Cross-project port:
 *   upstream: pokediamond:arm9/lib/NitroSDK/src/FX.c
 *   function: FX_Init
 *   target:   func_02003b14 (0x02003b14, size 0x4)
 *
 * Compiles with `.legacy.c` routing (mwcc 1.2/sp2p3 — exact SP match
 * to pokediamond's NitroSDK build flags). Brief 070 D1 callee remap.
 */

/* Called as the glyph drawing function when a text is only measured. */
void func_02003b14(int *state, int a1, int a2, int a3, int a4, int a5) {
    return;
}
