/* func_020467c0: leaf. Return the index of the first NULL slot in the
 * 32-entry pointer table data_0219da14, or -1 if all are non-null.
 *
 *     ldr r2, =data_0219da14 ; mov r0, #0
 *  .L_8: ldr r1,[r2,r0,lsl#2]; cmp r1,#0; bxeq lr   ; return i
 *        add r0,#1; cmp r0,#0x20; blt .L_8
 *        mvn r0,#0 ; bx lr                           ; return -1 */

extern void *data_0219da14[];

int func_020467c0(void) {
    int i;
    for (i = 0; i < 0x20; i++) {
        if (data_0219da14[i] == 0) return i;
    }
    return -1;
}
