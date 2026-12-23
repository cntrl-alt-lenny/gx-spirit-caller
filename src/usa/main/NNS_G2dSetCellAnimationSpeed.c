/* NNS_G2dSetCellAnimationSpeed: u32 setter at offset 0x10.
 *
 *     str r1, [r0, #0x10]
 *     bx  lr
 */

void NNS_G2dSetCellAnimationSpeed(void *p, int value) {
    *(int *)((char *)p + 0x10) = value;
}
