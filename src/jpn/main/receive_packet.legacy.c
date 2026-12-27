#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

extern volatile unsigned int data_0219ee14;
extern volatile unsigned int data_0219ee1c;
extern void *volatile data_0219ee40;
extern unsigned char *data_0219ee44;
extern volatile unsigned int data_0219ee48;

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
    while (data_0219ee1c == data_0219ee14) {
        data_0219ee40 = gOsThreadInfo.ptr_4;
        OS_SleepThread(0);
        data_0219ee40 = 0;
    }
    OS_RestoreIrq(state);
    buffer = data_0219ee44;
    do {
        if (data_0219ee48 - data_0219ee1c < 2) {
            data_0219ee1c = 0;
        }
        size = *(unsigned short *)(buffer + data_0219ee1c);
        if (size == 0) {
            data_0219ee1c = 0;
        }
    } while (size == 0);
    *out = size - 2;
    return data_0219ee44 + data_0219ee1c + 2;
}
