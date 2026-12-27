#include <nitro/os_irq.h>

/* The target rereads the queue cursor before indexing and after updating it. */
extern volatile unsigned int data_0219ee1c;
extern unsigned char *data_0219ee44;
extern volatile unsigned int data_0219ee48;

void throw_packet(void) {
    int state = OS_DisableIrq();

    data_0219ee1c = data_0219ee1c + *(unsigned short *)(data_0219ee44 + data_0219ee1c);
    if (data_0219ee1c >= data_0219ee48) {
        data_0219ee1c = 0;
    }
    OS_RestoreIrq(state);
}
