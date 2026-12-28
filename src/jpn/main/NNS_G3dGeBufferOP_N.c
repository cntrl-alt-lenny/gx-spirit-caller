/* Queue the command and its words together. Flush first if the whole command will not fit. */
#include <nitro/mi.h>

struct Buf {
    int count;
    int data[1];
};
extern struct Buf *gG3dGeBuffer;
extern volatile int gNNS_G3dGeIsSendingDL;
extern void NNS_G3dGeWaitSendDL(void);
extern void NNS_G3dGeFlushBuffer(void);

void NNS_G3dGeBufferOP_N(int command, void *parameters, int n) {
    if (gG3dGeBuffer != 0) {
        if (gNNS_G3dGeIsSendingDL != 0) {
            int idx = gG3dGeBuffer->count;

            if ((unsigned)(idx + 1 + n) <= 0xc0) {
                gG3dGeBuffer->count = idx + 1;
                gG3dGeBuffer->data[idx] = command;
                if (n == 0) {
                    return;
                }
                MIi_CpuCopyFast(parameters, &gG3dGeBuffer->data[gG3dGeBuffer->count], n * 4);
                gG3dGeBuffer->count += n;
                return;
            }
        }
        if (gG3dGeBuffer->count != 0) {
            NNS_G3dGeFlushBuffer();
        } else if (gNNS_G3dGeIsSendingDL != 0) {
            NNS_G3dGeWaitSendDL();
        }
    } else if (gNNS_G3dGeIsSendingDL != 0) {
        NNS_G3dGeWaitSendDL();
    }
    *(int *)0x04000400 = command;
    MIi_CpuSend32(parameters, (void *)0x04000400, n * 4);
}
