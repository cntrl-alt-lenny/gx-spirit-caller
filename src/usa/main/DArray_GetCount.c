/* DArray_GetCount: u32 getter at offset 0x0 (first-field accessor).
 *
 *     ldr r0, [r0, #0x0]
 *     bx  lr
 */

int DArray_GetCount(void *p) {
    return *(int *)p;
}
