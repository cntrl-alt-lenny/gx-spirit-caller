#include <nitro/os_irq.h>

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
extern struct { Alarm *head; Alarm *tail; } gOSi_AlarmQueue;
/* The IRQ primitive returns its previous mask in r0. */
extern void OSi_SetTimer(Alarm *alarm);
void Os_CancelAlarm(Alarm *a) {
    int irq = OS_DisableIrq();
    Alarm *next;
    if (a->handler == 0) {
        OS_RestoreIrq(irq);
        return;
    }
    next = a->next;
    if (next == 0)
        gOSi_AlarmQueue.tail = a->prev;
    else
        next->prev = a->prev;
    if (a->prev != 0)
        a->prev->next = next;
    else {
        gOSi_AlarmQueue.head = next;
        if (next != 0)
            OSi_SetTimer(next);
    }
    a->handler = 0;
    a->period = 0;
    OS_RestoreIrq(irq);
}
