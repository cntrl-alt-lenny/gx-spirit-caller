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
extern struct { Alarm *head; Alarm *tail; } data_021a65f4;
extern struct { unsigned char pad[0x3ff8]; unsigned int flags; } data_027e0000;
extern unsigned int func_020904f4(unsigned int mask);
extern u64 func_02092fc8(void);
extern void func_020933e4(Alarm *a, u64 time);
extern void func_0209359c(Alarm *a);
void func_020931bc(void) {
    Alarm *a;
    void (*callback)(void *);
    u64 now;
    Alarm *next;
    *(volatile unsigned short *)0x04000106 = 0;
    func_020904f4(0x10);
    *(unsigned int *)((unsigned int)&data_027e0000 + 0x3ff8) |= 0x10;
    now = func_02092fc8();
    a = data_021a65f4.head;
    if (!a) return;
    if (now < a->time) {
        func_0209359c(a);
        return;
    }
    if (!(data_021a65f4.head = a->next))
        data_021a65f4.tail = 0;
    else
        data_021a65f4.head->prev = 0;
    callback = a->callback;
    if (a->period == 0) a->callback = 0;
    if (callback) callback(a->arg);
    if (a->period != 0) {
        a->callback = callback;
        func_020933e4(a, 0);
    }
    a = data_021a65f4.head;
    if (a) func_0209359c(a);
}




