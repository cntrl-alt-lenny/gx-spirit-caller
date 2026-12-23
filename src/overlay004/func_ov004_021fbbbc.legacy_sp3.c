typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 unused00[0xc];
    u16 groupId;
    u16 entryFlag;
    u16 maxEntry;
    u16 multiBootFlag;
    u16 keySharing;
    u16 continuousSend;
    u16 beaconPeriod;
    u8 unused1A[0x18];
    u16 channel;
    u16 parentMaxSize;
    u16 childMaxSize;
    u8 unused38[8];
    int state;
    int mode;
    u8 unused48[0x1258];
    int sendBufferSize;
    int recvBufferSize;
} WirelessContext;

extern const char data_ov004_0220b354[];
extern const char data_ov004_0220b36c[];
extern const char data_ov004_0220b384[];
extern void (*data_ov004_02293c64)(unsigned int, const char *, ...);
extern WirelessContext *data_ov004_02293c68;
extern void func_02093bfc(void);
extern unsigned short func_0209e3ac(void);
extern int func_ov004_021fcbc0(void);
extern void func_ov004_021fcc30(int);

int func_ov004_021fbbbc(int mode, u16 groupId, u16 channel) {
    if (data_ov004_02293c68->state != 1) {
        func_02093bfc();
    }

    data_ov004_02293c68->recvBufferSize = 0x180;
    data_ov004_02293c68->sendBufferSize = 0xe0;
    if (data_ov004_02293c64 != 0) {
        data_ov004_02293c64(0x8000000, data_ov004_0220b354, data_ov004_02293c68->recvBufferSize);
    }
    if (data_ov004_02293c64 != 0) {
        data_ov004_02293c64(0x8000000, data_ov004_0220b36c, data_ov004_02293c68->sendBufferSize);
    }

    data_ov004_02293c68->mode = mode;
    func_ov004_021fcc30(3);
    data_ov004_02293c68->groupId = groupId;
    data_ov004_02293c68->channel = channel;
    data_ov004_02293c68->beaconPeriod = func_0209e3ac();
    data_ov004_02293c68->parentMaxSize = 0xd0;
    data_ov004_02293c68->childMaxSize = 0x44;
    data_ov004_02293c68->maxEntry = 2;
    data_ov004_02293c68->continuousSend = 0;
    data_ov004_02293c68->multiBootFlag = 0;
    data_ov004_02293c68->entryFlag = 1;
    data_ov004_02293c68->keySharing = mode == 2 ? 1 : 0;

    if (mode == 0 || mode == 2 || mode == 4) {
        return func_ov004_021fcbc0();
    }
    if (data_ov004_02293c64 != 0) {
        data_ov004_02293c64(0x8000000, data_ov004_0220b384, mode);
    }
    return 0;
}
