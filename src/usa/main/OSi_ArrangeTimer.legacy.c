#include <nitro/os_irq.h>
#include <nitro/os_time.h>

typedef unsigned long long u64;
typedef struct Alarm Alarm;
struct Alarm {
    void (*callback)(void *);
    void *arg;
    unsigned int tag;
    u64 time;
    Alarm *prev;
    Alarm *next;
    u64 period;
    u64 start;
};
extern struct {
    Alarm *head;
    Alarm *tail;
} data_021a65f4;

extern struct {
    unsigned char pad[0x3ff8];
    unsigned int flags;
} data_027e0000;

extern void OSi_InsertAlarm(Alarm *alarm, u64 time);
extern void OSi_SetTimer(Alarm *alarm);

void OSi_ArrangeTimer(void) {
    Alarm *a;

    void (*callback)(void *);
    u64 now;
    Alarm *next;

    *(volatile unsigned short *)0x04000106 = 0;
    OS_DisableIrqMask(0x10);
    *(unsigned int *)((unsigned int)&data_027e0000 + 0x3ff8) |= 0x10;
    now = OS_GetTick();
    a = data_021a65f4.head;
    if (!a) {
        return;
    }
    if (now < a->time) {
        OSi_SetTimer(a);
        return;
    }
    if (!(data_021a65f4.head = a->next)) {
        data_021a65f4.tail = 0;
    } else {
        data_021a65f4.head->prev = 0;
    }
    callback = a->callback;
    if (a->period == 0) {
        a->callback = 0;
    }
    if (callback) {
        callback(a->arg);
    }
    if (a->period != 0) {
        a->callback = callback;
        OSi_InsertAlarm(a, 0);
    }
    a = data_021a65f4.head;
    if (a) {
        OSi_SetTimer(a);
    }
}
