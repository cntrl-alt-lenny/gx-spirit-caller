/* SND_GetWaveDataCount: u32 getter at offset 0x38.
 *
 *     ldr r0, [r0, #0x38]
 *     bx  lr
 */

int SND_GetWaveDataCount(void *p) {
    return *(int *)((char *)p + 0x38);
}
