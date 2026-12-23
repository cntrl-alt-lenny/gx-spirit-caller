typedef unsigned char u8;

typedef struct {
    void *timerTask;
    u8 timers[4];
} ScreenWork;

typedef struct {
    u8 key[4];
} TimerKeys;

extern TimerKeys data_ov004_022095e4;
extern u8 data_ov004_02293bc4;
extern ScreenWork *data_ov004_02293bd4;

void func_ov004_021f02b8(void) {
    TimerKeys keys = data_ov004_022095e4;
    int i;

    for (i = 0; i < 4; i++) {
        if (data_ov004_02293bc4 == keys.key[i]) {
            data_ov004_02293bd4->timers[i] = 0x14;
            if (i & 1) {
                data_ov004_02293bd4->timers[i - 1] = 0;
                return;
            } else {
                data_ov004_02293bd4->timers[i + 1] = 0;
                return;
            }
        }
    }
}
