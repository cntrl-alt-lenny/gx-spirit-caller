/* OS_ReadOwnerOfLockWord: u16 getter at offset 0x4 (halfword load, zero-extended).
 *
 *     ldrh r0, [r0, #0x4]
 *     bx   lr
 */

unsigned short OS_ReadOwnerOfLockWord(void *p) {
    return *(unsigned short *)((char *)p + 0x4);
}
