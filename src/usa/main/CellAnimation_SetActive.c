/* CellAnimation_SetActive: u32 setter at offset 0x8 (counterpart of CellAnimation_IsPlaying).
 *
 *     str r1, [r0, #0x8]
 *     bx  lr
 */

void CellAnimation_SetActive(void *p, int value) {
    *(int *)((char *)p + 0x8) = value;
}
