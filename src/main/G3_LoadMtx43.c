/* G3_LoadMtx43: write 0x17 to MMIO 0x4000400, tail-call
 * GX_SendFifo48B. Twin of G3_MultMtx43.
 */

extern void GX_SendFifo48B(void *src, void *dst);

void G3_LoadMtx43(void *m) {
    *(volatile int *)0x4000400 = 0x17;
    GX_SendFifo48B(m, (void *)0x4000400);
}
