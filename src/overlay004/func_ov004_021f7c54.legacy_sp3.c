/* func_ov004_021f7c54: callback for the wireless scan. */

typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 apiid;
    u16 errcode;
    u16 unk_04[2];
    u16 state;
} ScanResult;

typedef struct {
    u8 unk_0000[0x1e4c];
    u8 stopped;
} SearchWork;

extern SearchWork *data_ov004_02293c2c;

extern void func_02093bfc(void);
extern void func_ov004_021f7a34(ScanResult *result);
extern int func_ov004_021f7de8(void);

void func_ov004_021f7c54(ScanResult *result) {
    if (result->errcode != 0) {
        return;
    }
    if (data_ov004_02293c2c->stopped != 0) {
        return;
    }
    if (result->apiid != 0x26) {
        return;
    }

    switch (result->state) {
    case 5:
        func_ov004_021f7a34(result);
        func_ov004_021f7de8();
        break;
    case 4:
        func_ov004_021f7de8();
        break;
    default:
        func_02093bfc();
        break;
    }
}
