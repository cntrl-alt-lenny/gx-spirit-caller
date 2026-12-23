/* func_0201e7b8: chained u16 getter — `obj->_0x18->_0x0` (u16).
 *
 *     ldr  r0, [r0, #0x18]
 *     ldrh r0, [r0, #0x0]
 *     bx   lr
 */

unsigned short func_0201e7b8(void *obj) {
    void *inner = *(void **)((char *)obj + 0x18);
    return *(unsigned short *)inner;
}
