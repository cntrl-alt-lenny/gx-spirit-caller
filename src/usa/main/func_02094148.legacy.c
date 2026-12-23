typedef unsigned int u32;
typedef struct {
    int flag;
    int field4;
    int field8;
    int fieldc;
    void (*callback)(void *);
    void *arg;
    u32 mode;
    void (*irq)(void);
} State;
extern State data_021a6630;
extern unsigned int func_020904f4(unsigned int mask);
extern void func_020906cc(unsigned int mask, void (*callback)(void));

void func_02094148(void *unused) {
    void (*callback)(void *);
    void *arg;
    func_020904f4(0x200000);
    *(volatile u32 *)0x04000600 = (data_021a6630.mode << 30) | (*(volatile u32 *)0x04000600 & ~0xc0000000u);
    func_020906cc(0x200000, data_021a6630.irq);
    data_021a6630.flag = 0;
    callback = data_021a6630.callback;
    arg = data_021a6630.arg;
    if (callback != 0) {
        callback(arg);
    }
}

