/* OS_IsRunOnEmulator: const-return — `return 0`.
 *
 *     mov r0, #0x0
 *     bx  lr
 */

int OS_IsRunOnEmulator(void) { return 0; }
