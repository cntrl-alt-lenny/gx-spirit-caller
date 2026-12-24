/* func_02087e2c: sibling of 02087d7c (different helper).
 *
 *     stmfd sp!, {lr}; sub sp, sp, #4
 *     ldr r0, [r0]; cmp r0, #0
 *     addeq sp, sp, #4; ldmfdeq sp!, {pc}
 *     ldrb r0, [r0, #0x3c]
 *     bl SND_SetPlayerChannelPriority(p[60])
 *     add sp, sp, #4; ldmfd sp!, {pc}
 */
extern void SND_SetPlayerChannelPriority(unsigned char x, int);

void func_02087e2c(unsigned char **pp, int arg1) {
    unsigned char *p = *pp;
    if (p == 0) return;
    SND_SetPlayerChannelPriority(p[60], arg1);
}
