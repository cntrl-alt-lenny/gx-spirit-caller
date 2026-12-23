/* OS_SetThreadDestructor: u32 setter at offset 0xb4.
 *
 *     str r1, [r0, #0xb4]
 *     bx  lr
 */

void OS_SetThreadDestructor(void *p, int value) {
    *(int *)((char *)p + 0xb4) = value;
}
