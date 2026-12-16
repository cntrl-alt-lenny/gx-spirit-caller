typedef struct Obj Obj;
extern char *data_0219dc90;
extern char data_020ffa90[];
extern char data_020ff9c4[];

extern void func_0204548c(int, int, int);
/* Both definitions say void, but this caller uses the allocation and formatted length in r0. */
extern void *func_020454cc(int, int);
extern int func_0204f040(char *, int, int, int);
extern int func_020aaddc(const char *);
extern void func_02050054(int, int);
extern void func_02094688(const void *, void *, int);
extern void func_0204f310(int, int, int, int);
extern void *func_020498f0(void);
extern void func_020498dc(int);
extern Obj *func_02068f78(void *, int, int, int, int, int, int, int, int);
extern int func_0204aaf4(int);
extern int func_02049038(int, char *, char *);
extern int func_0204f0a8(int);
extern int func_02051618(int);
extern void func_0204b034(int);
extern void func_0204a4f0(void *, int, int);

#define FIELD(o) (*(int *)((char *)func_020498f0() + (o)))

void func_0205142c(int a, void *b, int c, int d, int e, int f) {
    char buf[0x100];
    char *old = data_0219dc90;
    int n;

    if (old != 0) {
        func_0204548c(4, (int)old, 0);
        data_0219dc90 = 0;
    }
    if (b != 0) {
        n = func_0204f040(buf, -1, 0x20, 3);
        n = 0x100 - n - func_020aaddc(data_020ffa90);
        data_0219dc90 = func_020454cc(4, n);
        if (data_0219dc90 == 0) {
            func_02050054(9, -0x13881);
            return;
        }
        func_02094688(b, data_0219dc90, n);
        (data_0219dc90 + n)[-1] = 0;
    }
    func_0204f310(0, a, c, d);
    FIELD(0x474) = e;
    FIELD(0x478) = f;
    func_020498dc(2);
    if (FIELD(0xe4) == 0) {
        FIELD(0xe4) = (int)func_02068f78(*(void **)((char *)func_020498f0() + 0x2f4),
            FIELD(0x2f4), FIELD(0x2f8), 0, 0x14, 1, 0, (int)func_0204a4f0, 0);
    }
    if (FIELD(0xe4) == 0) {
        if (func_0204aaf4(5) != 0) return;
    }
    func_02049038(3, data_020ff9c4, 0);
    if (func_0204aaf4(func_0204f0a8(FIELD(0x200))) != 0) return;
    if (FIELD(0x10) == 0) {
        func_02051618(FIELD(0x200));
    }
    func_0204b034(0);
}
