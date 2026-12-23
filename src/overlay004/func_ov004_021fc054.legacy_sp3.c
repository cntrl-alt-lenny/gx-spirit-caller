typedef unsigned short u16;

typedef struct {
    u16 unk0;
    u16 err;
    u16 pad4[2];
    u16 channel;
    u16 busy;
} Result;

typedef struct {
    char pad0[0x5e];
    u16 best;
    u16 mask;
} Work;

typedef void (*LogFunc)(int, const char *, ...);

extern LogFunc data_ov004_02293c64;
extern char data_ov004_0220b3b8[];
extern Work *data_ov004_02293c68;

extern void func_ov004_021fcc10(int err);
extern void func_ov004_021fcc30(int state);
extern int func_ov004_021fc130(u16 channel);

void func_ov004_021fc054(Result *r) {
    u16 channel;
    int ret;

    if (r->err != 0) {
        func_ov004_021fcc10(r->err);
        func_ov004_021fcc30(9);
        return;
    }
    if (data_ov004_02293c64 != 0) {
        data_ov004_02293c64(0x8000000, data_ov004_0220b3b8, r->channel, r->busy);
    }
    channel = r->channel;
    if (data_ov004_02293c68->best > r->busy) {
        data_ov004_02293c68->best = r->busy;
        data_ov004_02293c68->mask = 1 << (channel - 1);
    } else {
        if (data_ov004_02293c68->best == r->busy) {
            data_ov004_02293c68->mask |= 1 << (channel - 1);
        }
    }
    ret = func_ov004_021fc130(channel + 1);
    if (ret == 0x18) {
        func_ov004_021fcc30(7);
        return;
    }
    if (ret == 2) {
        return;
    }
    func_ov004_021fcc30(9);
}
