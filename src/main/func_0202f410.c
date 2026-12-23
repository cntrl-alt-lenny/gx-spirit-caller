/* func_0202f410: x == 0x1A6C as a 0/1 result, branch form.
 *
 *     ldr r1,=0x1A6C; cmp r0,r1; bne .L; mov r0,#1; bx lr
 *  .L: mov r0,#0; bx lr
 */

int func_0202f410(int x) {
    switch (x) {
    case 0x1A6C:
        return 1;
    }
    return 0;
}
