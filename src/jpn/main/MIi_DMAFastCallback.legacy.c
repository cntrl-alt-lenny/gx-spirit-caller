typedef struct {
    volatile int flag;  /* MI_SendGXCommandAsyncFast waits for this to clear */
    char pad[0x10 - 4];
    void (*callback)(void *);
    void *arg;
} T_0209413c;

extern T_0209413c gMiGxCommandState;

void MIi_DMAFastCallback(void *unused) {
    void (*callback)(void *);
    void *arg;
    gMiGxCommandState.flag = 0;
    callback = gMiGxCommandState.callback;
    arg = gMiGxCommandState.arg;
    if (callback != 0) {
        callback(arg);
    }
}
