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
extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int unused0);
extern u64 func_02092fc8(void);
extern void func_020933e4(Alarm *a, u64 time);
extern void func_02093b08(void);
void func_0209336c(Alarm *a, u64 delay, void (*handler)(void *), void *arg) {
    int irq;
    if (a == 0 || a->handler != 0) {
        func_02093b08();
    }
    irq = OS_DisableIrq();
    a->period = 0;
    a->handler = handler;
    a->arg = arg;
    func_020933e4(a, delay + func_02092fc8());
    OS_RestoreIrq(irq);
}
