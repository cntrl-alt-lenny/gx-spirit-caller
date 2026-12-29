#include "../game/model_resources.h"
#include <nnsys/g3d_ge.h>
#include <nitro/mi.h>

struct Buf {
    int count;
    int data[1];
};
extern struct Buf *gG3dGeBuffer;
extern int gNNS_G3dGeIsSendingDL;

void NNS_G3dGeFlushBuffer(void) {
    struct Buf *b;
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
    MIi_CpuSend32(b->data, (void *)0x04000400, n * 4);
    gG3dGeBuffer->count = 0;
}
