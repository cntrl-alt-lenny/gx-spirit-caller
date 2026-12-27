#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

typedef unsigned long long u64;
typedef struct Alarm Alarm;
struct Alarm {
    void (*handler)(void *);
    void *arg;
    unsigned int tag;
    u64 time;
    Alarm *prev;
    Alarm *next;
    u64 period;
    u64 start;
};
extern void OS_CreateAlarm(int *p);
extern void OS_SetAlarm(Alarm *alarm, u64 delay, void (*handler)(void *), void *arg);
extern void OSi_SleepAlarmCallback(void **obj);
extern void **data_021a63c8;

void OS_Sleep(unsigned int delay) {
    Alarm alarm;
    void *thread;
    int irq;

    OS_CreateAlarm((int *)&alarm);
    thread = *data_021a63c8;
    irq = OS_DisableIrq();
    *(Alarm **)((char *)thread + 0xb0) = &alarm;
    OS_SetAlarm(&alarm, ((u64)delay * 0x82ea) >> 6, (void (*)(void *)) OSi_SleepAlarmCallback,
        &thread);
    while (thread != 0) {
        OS_SleepThread(0);
    }
    OS_RestoreIrq(irq);
}
