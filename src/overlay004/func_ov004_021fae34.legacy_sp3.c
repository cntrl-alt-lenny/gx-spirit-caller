/* func_ov004_021fae34: parent-side multiboot state callback. Tracks each
 * child's progress in the per-stage bitmaps and drives the parent state. */

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u8 user[0x16];
    u8 macAddress[6];
    u16 playerNo;
} ChildInfo;

typedef struct {
    u16 state;
    u16 connectBmp;
    u16 requestBmp;
    u16 entryBmp;
    u16 downloadBmp;
    u16 bootableBmp;
    u16 rebootBmp;
    ChildInfo child[1];
    u8 segmentBuffer[0x10000];
    u8 unk_1002c[0x14];
    u8 commWork[0xb100];
    void *commWorkPtr;
    void *segmentPtr;
} ParentWork;

typedef struct {
    u8 unk_0[0xa];
    u8 macAddress[6];
} ConnectInfo;

typedef struct {
    u16 errcode;
} ErrorInfo;

extern ParentWork *data_ov004_02293c48;

extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int mask);
extern void func_02093bfc(void);
extern void func_02094688(const void *src, void *dst, unsigned int size);
extern char *func_020a1da0(unsigned int aid);
extern void func_020a39ec(void);
extern int func_ov004_021face4(u16 aid);
extern u16 func_ov004_021fae0c(void);
extern void func_ov004_021fae20(u16 state);
extern void func_ov004_021fb3f0(u16 aid);
extern void func_ov004_021fb4d4(u16 aid);
extern void func_ov004_021fb5b8(u16 aid);

static inline void AddBitmap(u16 *bitmap, u16 aid) {
    int saved = OS_DisableIrq();
    *bitmap |= 1 << aid;
    OS_RestoreIrq(saved);
}

static inline void CopyMacAddress(const u8 *src, u8 *dst) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
}

static inline void RemoveChild(u16 aid) {
    u16 mask = ~(1 << aid);
    int saved = OS_DisableIrq();
    data_ov004_02293c48->connectBmp &= mask;
    data_ov004_02293c48->requestBmp &= mask;
    data_ov004_02293c48->entryBmp &= mask;
    data_ov004_02293c48->downloadBmp &= mask;
    data_ov004_02293c48->bootableBmp &= mask;
    data_ov004_02293c48->rebootBmp &= mask;
    OS_RestoreIrq(saved);
}

void func_ov004_021fae34(u16 aid, u32 status, void *arg) {
    switch (status) {
    case 1:
        break;

    case 2:
        if (func_ov004_021fae0c() != 2) {
            break;
        }
        AddBitmap(&data_ov004_02293c48->connectBmp, aid);
        CopyMacAddress(((ConnectInfo *)arg)->macAddress,
                       data_ov004_02293c48->child[aid - 1].macAddress);
        data_ov004_02293c48->child[aid - 1].playerNo = aid;
        break;

    case 3:
        if (func_ov004_021face4(aid) != 6) {
            RemoveChild(aid);
        }
        break;

    case 10: {
        char *user;

        if (func_ov004_021fae0c() != 2) {
            func_ov004_021fb4d4(aid);
            break;
        }
        data_ov004_02293c48->requestBmp |= 1 << aid;
        func_ov004_021fb5b8(aid);
        user = func_020a1da0(aid);
        if (user != 0) {
            func_02094688(user, data_ov004_02293c48->child[aid - 1].user, 0x16);
        }
        break;
    }

    case 5:
        break;

    case 14:
        data_ov004_02293c48->requestBmp &= ~(1 << aid);
        data_ov004_02293c48->entryBmp |= 1 << aid;
        if (func_ov004_021fae0c() == 3) {
            func_ov004_021fb3f0(aid);
        }
        break;

    case 4:
        break;

    case 6:
        break;

    case 7:
        data_ov004_02293c48->downloadBmp &= ~(1 << aid);
        data_ov004_02293c48->bootableBmp |= 1 << aid;
        break;

    case 8:
        break;

    case 9:
        data_ov004_02293c48->bootableBmp &= ~(1 << aid);
        data_ov004_02293c48->rebootBmp |= 1 << aid;
        if (data_ov004_02293c48->connectBmp == data_ov004_02293c48->rebootBmp) {
            func_020a39ec();
        }
        break;

    case 11:
        break;

    case 12:
        if (func_ov004_021fae0c() == 4) {
            func_ov004_021fae20(5);
        } else {
            func_ov004_021fae20(0);
        }
        if (data_ov004_02293c48->segmentPtr != 0) {
            data_ov004_02293c48->segmentPtr = 0;
        }
        if (data_ov004_02293c48->commWorkPtr != 0) {
            data_ov004_02293c48->commWorkPtr = 0;
        }
        break;

    case 13:
        switch (((ErrorInfo *)arg)->errcode) {
        case 8:
            break;
        case 1:
        case 2:
        case 9:
            func_ov004_021fae20(7);
            break;
        }
        break;

    default:
        func_02093bfc();
        break;
    }
}
