/* Mb_GetGameGroupId: double-deref getter — return (*data)->f_8.
 *
 *     ldr r0, .L_020a36d8
 *     ldr r0, [r0, #0x0]
 *     ldr r0, [r0, #0x8]
 *     bx  lr
 *  .L_020a36d8: .word gMbCommWork
 */

extern char gMbCommWork[];

int Mb_GetGameGroupId(void) {
    char *p = *(char **)gMbCommWork;
    return *(int *)(p + 0x8);
}
