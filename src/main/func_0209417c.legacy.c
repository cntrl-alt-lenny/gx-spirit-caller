typedef unsigned int u32;
typedef void (*Callback)(void *);
struct State {
    volatile int flag;  /* cleared by func_0209413c from the DMA interrupt */
    int channel;
    int field8;
    int fieldc;
    Callback callback;
    void *arg;
};
extern struct State data_021a6710;
extern void func_02093c90(int channel, unsigned int mode);
extern void func_02093c20(int channel, int source, u32 size, int direction);
extern void func_02093dc8(int ch);
extern void func_020906dc(int channel, void (*callback)(void), int arg);
extern void func_0209413c(void);
extern void func_01ff8770(int ch, int sad, int dad, int ctrl);
void func_0209417c(int channel, int source, u32 size, Callback callback, void *arg) {
    if (size == 0) {
        if (callback == 0) return;
        callback(arg);
        return;
    }
    while (data_021a6710.flag != 0) {}
    data_021a6710.flag = 1;
    data_021a6710.channel = channel;
    data_021a6710.callback = callback;
    data_021a6710.arg = arg;
    func_02093c90(channel, 0x38000000);
    func_02093c20(channel, source, size, 0);
    func_02093dc8(channel);
    func_020906dc(channel, func_0209413c, 0);
    func_01ff8770(channel, source, 0x04000400, 0xfc400000 | (size >> 2));
}

