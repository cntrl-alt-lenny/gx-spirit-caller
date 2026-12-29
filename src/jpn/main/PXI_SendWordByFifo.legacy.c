/* Return -1 on an error and -2 if the queue is full. */
#include <nitro/pxi.h>
#include <nitro/os_irq.h>

typedef struct {
    unsigned int tag  : 5;
    unsigned int flag  : 1;
    unsigned int data  : 26;
} Cmd;

int PXI_SendWordByFifo(int tag, int data, int flag) {
    Cmd word;
    volatile unsigned short *cnt = (volatile unsigned short *)0x04000184;
    word.tag = tag;
    word.flag = flag;
    word.data = data;
    if (*cnt & 0x4000) {
        *cnt |= 0xc000;
        return -1;
    }
    {
        int irqState = OS_DisableIrq();
        if (*cnt & 0x2) {
            OS_RestoreIrq(irqState);
            return -2;
        }
        *(volatile unsigned int *)0x04000188 = *(unsigned int *)&word;
        OS_RestoreIrq(irqState);
        return 0;
    }
}
