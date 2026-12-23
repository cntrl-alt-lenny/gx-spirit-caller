#include "../game/irq_callback.h"

typedef unsigned long long u64;
typedef signed long long s64;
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
extern u64 func_02092fc8(void);
extern unsigned int func_0209053c(unsigned int mask);
extern void func_020931ac(void *x);
void func_0209359c(Alarm *a) {
    s64 delta;
    unsigned short count;
    u64 now = func_02092fc8();
    *(volatile unsigned short *)0x04000106 = 0;
    delta = a->time - now;
    func_020905a8(1, func_020931ac, 0);
    count = 0;
    if (delta < 0) {
        count = 0xfffe;
    } else if (delta < 0x10000) {
        count = ~delta;
    }
    *(volatile unsigned short *)0x04000104 = count;
    *(volatile unsigned short *)0x04000106 = 0xc1;
    func_0209053c(0x10);
}
