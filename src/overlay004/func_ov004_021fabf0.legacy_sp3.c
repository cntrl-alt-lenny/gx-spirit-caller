typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 macAddress[6];
    u16 playerNo;
    u8 user[0x16];
} ChildInfo;

typedef struct {
    u16 state;
    u16 connectBmp;
    u8 unk_4[0x20];
    ChildInfo child[1];
} ParentWork;

extern ParentWork *data_ov004_02293c48;

u16 func_ov004_021fabf0(const u8 *macAddress) {
    ParentWork *work = data_ov004_02293c48;
    u16 bmp = work->connectBmp;
    u16 i;

    for (i = 1; i < 2; i++) {
        if (bmp & (1 << i)) {
            const u8 *mac = work->child[i - 1].macAddress;

            if (macAddress[0] == mac[0] && macAddress[1] == mac[1] &&
                macAddress[2] == mac[2] && macAddress[3] == mac[3] &&
                macAddress[4] == mac[4] && macAddress[5] == mac[5]) {
                return work->child[i - 1].playerNo;
            }
        }
    }
    return 0;
}
