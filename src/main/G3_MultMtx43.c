/* G3_MultMtx43: write 0x19 to MMIO 0x4000400, tail-call
 * GX_SendFifo48B. Twin of G3_MultMtx33.
 */

extern int GX_SendFifo48B(int x);

int G3_MultMtx43(int x) {
    *(volatile int *)0x4000400 = 0x19;
    return GX_SendFifo48B(x);
}
