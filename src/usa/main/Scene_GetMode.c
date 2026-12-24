/* Scene_GetMode: read pointer field at offset 0xb64 of `gSharedState`.
 *
 * Sibling of Sleep_IsDisabled — same `return *(data + N)` shape with a non-zero offset.
 *
 * 3 insns + 1 pool = 0x10 bytes.
 */

extern char gSharedState[];

void *Scene_GetMode(void) {
    return *(void **)(gSharedState + 0xb64);
}
