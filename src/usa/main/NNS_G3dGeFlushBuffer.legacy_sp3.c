#include <nitro/mi.h>

struct Buf {
    int count;
    int data[1];
};
extern struct Buf *data_021a4740;
extern int data_021a4744;
extern void NNS_G3dGeWaitSendDL(void);

void NNS_G3dGeFlushBuffer(void) {
    struct Buf *b;
    int n;

    if (data_021a4744 != 0) {
        NNS_G3dGeWaitSendDL();
    }
    b = data_021a4740;
    if (b == 0) {
        return;
    }
    n = b->count;
    if (n == 0) {
        return;
    }
    MIi_CpuSend32(b->data, (void *)0x04000400, n * 4);
    data_021a4740->count = 0;
}
