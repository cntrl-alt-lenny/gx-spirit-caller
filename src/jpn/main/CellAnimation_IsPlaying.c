/* CellAnimation_IsPlaying: u32 getter at offset 0x8.
 *
 *     ldr r0, [r0, #0x8]
 *     bx  lr
 */

int CellAnimation_IsPlaying(void *p) {
    return *(int *)((char *)p + 0x8);
}
