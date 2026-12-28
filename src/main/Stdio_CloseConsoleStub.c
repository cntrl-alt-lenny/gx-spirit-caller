/* Stdio_CloseConsoleStub: const-return — `return 0`.
 *
 *     mov r0, #0x0
 *     bx  lr
 */

int Stdio_CloseConsoleStub(void) { return 0; }
