/* func_02033578: 2-u32 setter at offsets 0xe90 and 0xe94.
 *
 *     str r1, [r0, #0xe90]
 *     str r2, [r0, #0xe94]
 *     bx  lr
 */

void func_02033578(void *obj, int a, int b) {
    *(int *)((char *)obj + 0xe90) = a;
    *(int *)((char *)obj + 0xe94) = b;
}
