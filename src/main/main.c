/* main: game entry point (C main), ARM-mode.
 *
 *     stmdb sp!, {r3, lr}
 *     bl Main_Init
 *     bl Main_RunLoop
 *     ldmia sp!, {r3, pc}
 *
 * 4 ARM instructions = 16 bytes. Two calls into the game's init /
 * main-loop pair, then returns. The first (Main_Init, 0x190
 * bytes) is likely the NitroSDK / game init. The second
 * (Main_RunLoop, 0x250 bytes) is likely the top-level game loop —
 * on NDS, main typically never returns, so this function's return
 * path only runs in exceptional cases.
 *
 * Declared as `void main(void)` in `runtime.h` — the baserom's
 * 0x10-byte body has no `mov r0, #0` before the pop, which is what
 * a C `int main()` would emit. Matches the void signature.
 */

extern void Main_Init(void);
extern void Main_RunLoop(void);

void main(void) {
    Main_Init();
    Main_RunLoop();
}
