/* Gpi_SetErrorString: tail-call into Gpi_CopyString(*p, b, 0x100).
 *
 *     ldr ip, .L_0205ffd0
 *     ldr r0, [r0, #0x0]                  ; deref arg0
 *     mov r2, #0x100
 *     bx  ip
 *  .L_0205ffd0: .word Gpi_CopyString
 */

extern void Gpi_CopyString(char *dst, char *src, int n);

void Gpi_SetErrorString(void *p, char *msg) {
    Gpi_CopyString(*(char **)p, msg, 0x100);
}
