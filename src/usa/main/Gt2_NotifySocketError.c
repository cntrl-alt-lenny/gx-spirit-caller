typedef struct Obj02061e88 Obj02061e88;
typedef void (*Cb02061e88)(Obj02061e88 *self);

struct Obj02061e88 {
    char       _pad_00[0x14];
    int        f14;
    char       _pad_18[0x4];
    int        f1c;
    char       _pad_20[0x4];
    Cb02061e88 f24;
};

extern char gGt2SocketAssertText[];
extern char gGt2CallbackFileName[];
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern void Gt2_FreeSocket(Obj02061e88 *self);

int Gt2_NotifySocketError(Obj02061e88 *self) {
    if (self == 0) {
        Assert_Fail(gGt2SocketAssertText, gGt2CallbackFileName, 0, 0x1b);
    }
    if (self == 0) {
        return 1;
    }
    if (self->f24 == 0) {
        return 1;
    }
    self->f1c += 1;
    self->f24(self);
    self->f1c -= 1;
    if (self->f14 != 0 && self->f1c == 0) {
        Gt2_FreeSocket(self);
        return 0;
    }
    return 1;
}
