#include "game/geometry_state.h"
#include "game/hw_registers.h"
#include "game/model_resources.h"
#include <nnsys/g3d_ge.h>
#include <nitro/mi.h>

void NNS_G3dGeFlushBuffer(void) {
    GeometryBuffer *b;
    int n;

    if (gNNS_G3dGeIsSendingDL != 0) {
        NNS_G3dGeWaitSendDL();
    }
    b = gG3dGeBuffer;
    if (b == 0) {
        return;
    }
    n = b->count;
    if (n == 0) {
        return;
    }
    MIi_CpuSend32(b->data, (void *)REG_ADDR_GXFIFO, n * 4);
    gG3dGeBuffer->count = 0;
}
