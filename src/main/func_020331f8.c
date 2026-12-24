/* func_020331f8: thunk — `DWC_CheckValidConsole(p + 0xe3c)`.
 *
 *     ldr ip, =DWC_CheckValidConsole
 *     add r0, r0, #0x23c
 *     add r0, r0, #0xc00     ; total: +0xe3c (split because not rot-8)
 *     bx  ip
 */

extern int DWC_CheckValidConsole(void *p);

int func_020331f8(void *p) {
    return DWC_CheckValidConsole((char *)p + 0xe3c);
}
