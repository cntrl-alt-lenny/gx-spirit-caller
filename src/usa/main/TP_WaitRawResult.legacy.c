extern void TP_WaitBusy(int mask);

typedef struct {
    unsigned short x, y;
} Pair;
struct S0209a1b8 {
    unsigned char pad0[4];
    Pair a;
    Pair b;
    unsigned char pad0c[0x34 - 0xc];
    unsigned short f34;
};
extern struct S0209a1b8 data_021a82b4;

int TP_WaitRawResult(Pair *out) {
    TP_WaitBusy(1);
    if (data_021a82b4.f34 & 1) {
        return 1;
    }
    out[0] = data_021a82b4.a;
    out[1] = data_021a82b4.b;
    return 0;
}
