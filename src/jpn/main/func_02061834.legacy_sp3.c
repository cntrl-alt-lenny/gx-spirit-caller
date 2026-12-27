typedef struct Obj Obj;
struct Obj {
    int f0;
    char pad4[8];
    int f0c;
    int f10;
    int f14;
    char pad18[4];
    int f1c;
};
typedef struct Self Self;
typedef void (*Callback)(Self *, int, char *, int, int);
struct Self {
    char pad0[8];
    Obj *f8;
    char padc[24];
    int f24;
    char pad28[112];
    char *f98;
};
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern void *DArray_GetItem(char *array, int index);
extern void Gt2_FreeSocket(Obj *self);
extern char data_02101414[];
extern char data_02101404[];
int func_02061834(Self *self, int arg1, char *arg2, int arg3, int arg4) {
    void *cb;
    if (self == 0) {
        Assert_Fail(data_02101414, data_02101404, 0, 0x101);
    }
    if (self == 0) return 1;
    cb = DArray_GetItem(self->f98, arg1);
    if (cb == 0) return 1;
    if (arg3 == 0 || arg2 == 0) {
        arg2 = 0;
        arg3 = 0;
    }
    self->f24 += 1;
    self->f8->f1c += 1;
    (*(Callback *)cb)(self, arg1, arg2, arg3, arg4);
    self->f24 -= 1;
    self->f8->f1c -= 1;
    if (self->f8->f14 != 0 && self->f8->f1c == 0) {
        Gt2_FreeSocket(self->f8);
        return 0;
    }
    return 1;
}
