/* NNS_G3dPlttSetPlttKey: u32 setter at offset 0x2c.
 *
 *     str r1, [r0, #0x2c]
 *     bx  lr
 */

void NNS_G3dPlttSetPlttKey(void *p, int value) {
    *(int *)((char *)p + 0x2c) = value;
}
