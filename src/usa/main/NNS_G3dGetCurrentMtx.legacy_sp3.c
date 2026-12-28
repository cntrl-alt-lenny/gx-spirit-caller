/* NNS_G3dGetCurrentMtx: reset the geometry-engine control registers, then for
 * each of a0/a1 (if non-null), busy-wait a poll function until it
 * returns 0, then (for a0 only) copy the resulting 4x4 matrix down to
 * 4x3. Finishes by re-arming the geometry FIFO IRQ registers. */

#include <nitro/g3.h>
#include <nnsys/g3d_ge.h>

struct MtxFx43;
extern void MTX_Copy44To43_(void *src, struct MtxFx43 *dst);
extern int G3X_GetVectorMtx(void *out);

void NNS_G3dGetCurrentMtx(void *a0, void *a1) {
    unsigned char mtxbuf[0x40];

    NNS_G3dGeFlushBuffer();
    *(volatile unsigned int *)0x04000440 = 0;
    *(volatile unsigned int *)0x04000444 = 0;
    *(volatile unsigned int *)0x04000454 = 0;

    if (a0 != 0) {
        do {
        } while (G3X_GetClipMtx(mtxbuf) != 0);
        MTX_Copy44To43_(mtxbuf, a0);
    }

    if (a1 != 0) {
        do {
        } while (G3X_GetVectorMtx(a1) != 0);
    }

    *(volatile unsigned int *)0x04000448 = 1;
    *(volatile unsigned int *)0x04000440 = 2;
}
