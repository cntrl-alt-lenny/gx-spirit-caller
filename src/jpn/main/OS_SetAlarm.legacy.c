#include <nitro/os_irq.h>
#include <nitro/os_time.h>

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
/* The assembly primitive returns the previous IRQ mask in r0. */
extern void OSi_InsertAlarm(Alarm *a, u64 time);
extern void func_02093b08(void);
void OS_SetAlarm(Alarm *a, u64 delay, void (*handler)(void *), void *arg) {
    int irq;
    if (a == 0 || a->handler != 0) {
        func_02093b08();
    }
    irq = OS_DisableIrq();
    a->period = 0;
    a->handler = handler;
    a->arg = arg;
    OSi_InsertAlarm(a, delay + OS_GetTick());
    OS_RestoreIrq(irq);
}
