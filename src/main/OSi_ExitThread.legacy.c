#include <nitro/os_irq.h>

typedef struct {
    char pad[0xb4];
    void (*callback)(int);
} Thread;
extern Thread **data_021a63c8;
extern void OSi_ExitThread_Destroy(void);

void OSi_ExitThread(int value) {
    Thread *thread = *data_021a63c8;
    void (*callback)(int) = thread->callback;
    if (callback != 0) {
        thread->callback = 0;
        callback(value);
        OS_DisableIrq();
    }
    OSi_ExitThread_Destroy();
}
