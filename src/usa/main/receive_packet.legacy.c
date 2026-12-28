#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

extern volatile unsigned int gCpsReceiveWriteOffset;
extern volatile unsigned int gCpsReceiveReadOffset;
extern void *volatile gCpsReceiveWaitThread;
extern unsigned char *gCPS_ReceiveBuffer;
extern volatile unsigned int gCpsReceiveBufferSize;

typedef struct {
    char pad[0xa4];
    int *f_a4;
} child_a4_t;

typedef struct {
    char pad[4];
    child_a4_t *ptr_4;
} data_021a63d0_t;

extern data_021a63d0_t gOsThreadInfo;

void *receive_packet(int *out) {
    int state = OS_DisableIrq();
    unsigned short size;
    unsigned char *buffer;
    while (gCpsReceiveReadOffset == gCpsReceiveWriteOffset) {
        gCpsReceiveWaitThread = gOsThreadInfo.ptr_4;
        OS_SleepThread(0);
        gCpsReceiveWaitThread = 0;
    }
    OS_RestoreIrq(state);
    buffer = gCPS_ReceiveBuffer;
    do {
        if (gCpsReceiveBufferSize - gCpsReceiveReadOffset < 2) {
            gCpsReceiveReadOffset = 0;
        }
        size = *(unsigned short *)(buffer + gCpsReceiveReadOffset);
        if (size == 0) {
            gCpsReceiveReadOffset = 0;
        }
    } while (size == 0);
    *out = size - 2;
    return gCPS_ReceiveBuffer + gCpsReceiveReadOffset + 2;
}
