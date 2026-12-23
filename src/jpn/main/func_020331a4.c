/* func_020331a4: thunk — `DWC_CheckValidConsole(p + 0xe34)`.
 *
 *     ldr ip, =DWC_CheckValidConsole
 *     add r0, r0, #0x234
 *     add r0, r0, #0xc00     ; total: +0xe34 (split because not rot-8)
 *     bx  ip
 */

extern void DWC_CheckValidConsole(void *p);

void func_020331a4(void *p) {
    DWC_CheckValidConsole((char *)p + 0xe34);
}
