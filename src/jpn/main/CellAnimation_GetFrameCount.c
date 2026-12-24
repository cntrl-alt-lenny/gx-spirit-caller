/* CellAnimation_GetFrameCount: chained u16 getter — `obj->_0x18->_0x0` (u16).
 *
 *     ldr  r0, [r0, #0x18]
 *     ldrh r0, [r0, #0x0]
 *     bx   lr
 */

unsigned short CellAnimation_GetFrameCount(void *obj) {
    void *inner = *(void **)((char *)obj + 0x18);
    return *(unsigned short *)inner;
}
