typedef struct {
    volatile int flag;  /* MI_SendGXCommandAsyncFast waits for this to clear */
    char pad[0x10 - 4];
    void (*callback)(void *);
    void *arg;
} T_0209413c;

extern T_0209413c data_021a6710;

void MIi_DMAFastCallback(void *unused) {
    void (*callback)(void *);
    void *arg;
    data_021a6710.flag = 0;
    callback = data_021a6710.callback;
    arg = data_021a6710.arg;
    if (callback != 0) {
        callback(arg);
    }
}
