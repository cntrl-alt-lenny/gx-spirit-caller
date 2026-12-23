/* func_0202eeb4: 3-way membership test. mwcc factors the common base
 * 0x18C3 into r2 and forms 0x191C (=+0x59) and 0x1A2F (=+0x16C) via
 * `addne r1,r2,#K`, so write the comparands as the bare constants in
 * an || chain and let the strength-reducer share the base.
 *
 *     ldr r2,=0x18C3; cmp r0,r2; addne r1,r2,#0x59; cmpne r0,r1
 *     addne r1,r2,#0x16C; cmpne r0,r1; bne .L; mov r0,#1; bx lr
 */

int func_0202eeb4(int x) {
    switch (x) {
    case 0x18C3:
    case 0x191C:
    case 0x1A2F:
        return 1;
    }
    return 0;
}
