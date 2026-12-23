/* func_ov004_021f9e90: start the wireless search. Allocates the work area,
 * starts the wireless library, waits until it is idle, fills in the scan
 * settings (with the owner's nickname in the network name) and begins
 * scanning. Returns 1 when the scan has started; frees the work area and
 * returns 0 otherwise. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

typedef struct {
    u16 apiid;
    u16 errcode;
} Callback;

typedef struct {
    u8 language;
    u8 color;
    u8 month;
    u8 day;
    u16 nickname[10];
    u16 nicknameLength;
    u16 comment[26];
    u16 commentLength;
} OwnerInfo;

typedef struct {
    u8 id[8];
    u8 unk_08;
    u8 searching;
    u8 unk_0a[2];
    u16 nickname[10];
} NetworkName;

typedef struct {
    void *scanBuf;
    u16 scanBufSize;
    u16 channelList;
    u16 maxChannelTime;
    u8 bssid[6];
    u16 scanType;
    u16 nameLength;
    NetworkName name;
    u16 nameMatchLength;
    u16 unk_36[7];
} ScanParam;

typedef struct {
    u16 state;
    u16 unk_02[0x3df];
} WirelessStatus;

typedef struct {
    u8 bssid[6];
    u8 searching;
} FoundParent;

typedef struct {
    u8 wirelessWork[0xf00];
    u8 scanBuf[0x400];
    FoundParent found[16];
    void (*callback)(int result);
    ScanParam scan;
    WirelessStatus status;
    u64 startTime;
    void *task;
    u8 endState;
    u8 pending;
    u8 timedOut;
    u8 unk_1b87[0x19];
} SearchWork;

extern const u8 data_ov004_02209918[];
extern const ScanParam data_ov004_02209924;
extern SearchWork *data_ov004_02293c40;

extern u64 func_020930b0(void);
extern void func_020939a4(u8 *out);
extern void func_02094688(const void *src, void *dst, u32 size);
extern u16 func_0209e308(void);
extern int func_0209e788(int *buf);
extern int func_0209f070(int a0, int a1, int a2);
extern void func_ov004_021f9874(int task, u8 *arg);
extern void func_ov004_021f9c94(Callback *arg);
extern int func_ov004_021f9e50(void);
extern void func_ov004_021ff92c(void **block);
extern void *func_ov004_021ff97c(u32 size, int align);
extern void *func_ov004_02200b60(int list, void (*func)(int, u8 *), u8 *arg, int priority);

int func_ov004_021f9e90(void (*callback)(int result)) {
    OwnerInfo owner;

    data_ov004_02293c40 = func_ov004_021ff97c(sizeof(SearchWork), 0x20);
    data_ov004_02293c40->callback = callback;
    data_ov004_02293c40->startTime = func_020930b0();

    if (func_0209f070((int)data_ov004_02293c40, (int)func_ov004_021f9c94, 3) == 2) {
        do {
            func_0209e788((int *)&data_ov004_02293c40->status);
        } while (data_ov004_02293c40->status.state != 2);

        data_ov004_02293c40->scan = data_ov004_02209924;
        data_ov004_02293c40->scan.scanBuf = data_ov004_02293c40->scanBuf;
        data_ov004_02293c40->scan.maxChannelTime = func_0209e308();
        func_020939a4((u8 *)&owner);
        func_02094688(data_ov004_02209918, data_ov004_02293c40->scan.name.id, 8);
        data_ov004_02293c40->scan.name.searching = 1;
        func_02094688(owner.nickname, data_ov004_02293c40->scan.name.nickname,
                      owner.nicknameLength * 2);

        if (func_ov004_021f9e50()) {
            data_ov004_02293c40->task = func_ov004_02200b60(0, func_ov004_021f9874, 0, 0x78);
            return 1;
        }
    }

    func_ov004_021ff92c((void **)&data_ov004_02293c40);
    return 0;
}
