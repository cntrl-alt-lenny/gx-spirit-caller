typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    void *buffer;
    u8 unused04[4];
    u16 channel;
    u8 unused0a[0x3a];
} ScanParam;

typedef struct {
    u16 state;
} ScanStatus;

typedef struct {
    u8 unused0000[0xf00];
    u8 scanBuffer[0x400];
    u8 work[0x348];
    ScanParam param;
    ScanStatus status;
} WifiWork;

extern WifiWork *data_ov004_02293c2c;
extern const ScanParam data_ov004_02209894;
extern void func_0209448c(int value, void *dest, unsigned int size);
extern int func_0209f070(void *buffer, void (*callback)(void *), int dma);
extern void func_0209e788(ScanStatus *status);
extern u16 func_0209e308(void);
extern void func_ov004_021f7c54(void *arg);
extern int func_ov004_021f7de8(void);

int func_ov004_021f7e28(void) {
    WifiWork *work;

    func_0209448c(0, data_ov004_02293c2c->work, 0x348);
    if (func_0209f070(data_ov004_02293c2c, func_ov004_021f7c54, 3) != 2) {
        return 0;
    }
    do {
        func_0209e788(&data_ov004_02293c2c->status);
        work = data_ov004_02293c2c;
    } while (work->status.state != 2);

    work->param = data_ov004_02209894;
    work->param.buffer = work->scanBuffer;
    data_ov004_02293c2c->param.channel = func_0209e308();
    return func_ov004_021f7de8() != 0;
}
