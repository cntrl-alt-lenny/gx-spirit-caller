/* Sends a list of 3D commands of `count` bytes: a short one through the command buffer, one of 0x100
 * bytes or more by DMA if a channel is set. gNNS_G3dGeIsSendingDL is 1 until the DMA is done. */
#include "game/gx_dma.h"
#include "game/geometry_state.h"
#include "game/dma.h"
#include "game/model_resources.h"
#include <nnsys/g3d_ge.h>

#include "game/irq_callback.h"

extern void simpleUnlock_(void *arg);

void NNS_G3dGeSendDL(unsigned char *ptr, unsigned int count) {
    if (count < 0x100 || gGxDmaChannel == -1) {
        NNS_G3dGeBufferOP_N(*(int *)ptr, (char *)ptr + 4, count / 4 - 1);
        return;
    }
    NNS_G3dGeFlushBuffer();
    gNNS_G3dGeIsSendingDL = 1;
    if (gNNS_G3dGeSendDLFast != 0) {
        MI_SendGXCommandAsyncFast(gGxDmaChannel, ptr, count, simpleUnlock_, &gNNS_G3dGeIsSendingDL);
    } else {
        MI_SendGXCommandAsync(gGxDmaChannel, ptr, count, simpleUnlock_, &gNNS_G3dGeIsSendingDL);
    }
}
