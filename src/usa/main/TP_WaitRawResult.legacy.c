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
extern struct S0209a1b8 gTpWork;

int TP_WaitRawResult(Pair *out) {
    TP_WaitBusy(1);
    if (gTpWork.f34 & 1) {
        return 1;
    }
    out[0] = gTpWork.a;
    out[1] = gTpWork.b;
    return 0;
}
