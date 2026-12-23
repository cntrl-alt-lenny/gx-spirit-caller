/* func_ov004_021f9c94: wireless callback for the search; restarts the scan. */

typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u16 apiid;
    u16 errcode;
    u16 unk_04[2];
    u16 state;
} Callback;

typedef struct {
    u8 unk_00[0x1b84];
    u8 endState;
    u8 pending;
    u8 timedOut;
} SearchWork;

extern SearchWork *data_ov004_02293c40;

extern void func_02093bfc(void);
extern void func_ov004_021f99c0(Callback *arg);
extern void func_ov004_021f9af8(Callback *arg);
extern int func_ov004_021f9e50(void);

void func_ov004_021f9c94(Callback *arg) {
    if (arg->errcode != 0) {
        return;
    }

    if (data_ov004_02293c40->endState != 0) {
        if (arg->apiid == 2) {
            data_ov004_02293c40->endState = 2;
        }
        return;
    }

    if (arg->apiid != 0x26) {
        return;
    }

    switch (arg->state) {
    case 5:
        if (data_ov004_02293c40->timedOut != 0) {
            func_ov004_021f99c0(arg);
        } else {
            func_ov004_021f9af8(arg);
        }
        func_ov004_021f9e50();
        break;
    case 4:
        func_ov004_021f9e50();
        break;
    default:
        func_02093bfc();
        break;
    }
}
