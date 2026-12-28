/* Card_CannotChangeControl: membership over 0x1652, 0x170A(+0xB8), 0x17D2(+0x180).
 * Common base 0x1652 held in r2, comparands via addne r1,r2,#K.
 *
 *     ldr r2,=0x1652; cmp r0,r2; addne r1,r2,#0xB8; cmpne r0,r1
 *     addne r1,r2,#0x180; cmpne r0,r1; bne .L; mov r0,#1; bx lr
 */

int Card_CannotChangeControl(int x) {
    switch (x) {
    case 0x1652:
    case 0x170A:
    case 0x17D2:
        return 1;
    }
    return 0;
}
