/* Fs_RejectRomWrite: const-return — `return 1`.
 *
 *     mov r0, #0x1
 *     bx  lr
 */

int Fs_RejectRomWrite(void) { return 1; }
