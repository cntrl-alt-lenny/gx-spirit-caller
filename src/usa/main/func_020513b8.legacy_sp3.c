#include "../game/match_record.h"

typedef struct Obj Obj;
extern char *data_0219dbb0;
extern char data_020ff9b0[];
extern char data_020ff8e4[];

extern void func_0204543c(int, int, int);
/* Both definitions say void, but this caller uses the allocation and formatted length in r0. */
extern void *func_0204547c(int, int);
extern int func_0204efcc(char *, int, int, int);
extern int func_020aace8(const char *);
extern void DwcMatch_Fail(int, int);
extern void func_02094688(const void *, void *, int);
extern void func_0204f29c(int, int, int, int);
extern void DwcMatch_SetState(int);
extern Obj *func_02068f04(void *, int, int, int, int, int, int, int, int);
extern int func_0204aa80(int);
extern int func_02048fc4(int, char *, char *);
extern int func_0204f034(int);
extern int func_020515a4(int);
extern void func_0204afc0(int);
extern void func_0204a47c(void *, int, int);

#define FIELD(o) (*(int *)((char *)DwcMatch_GetWork() + (o)))

void func_020513b8(int a, void *b, int c, int d, int e, int f) {
    char buf[0x100];
    char *old = data_0219dbb0;
    int n;

    if (old != 0) {
        func_0204543c(4, (int)old, 0);
        data_0219dbb0 = 0;
    }
    if (b != 0) {
        n = func_0204efcc(buf, -1, 0x20, 3);
        n = 0x100 - n - func_020aace8(data_020ff9b0);
        data_0219dbb0 = func_0204547c(4, n);
        if (data_0219dbb0 == 0) {
            DwcMatch_Fail(9, -0x13881);
            return;
        }
        func_02094688(b, data_0219dbb0, n);
        (data_0219dbb0 + n)[-1] = 0;
    }
    func_0204f29c(0, a, c, d);
    DwcMatch_GetWork()->unk46c = e;
    DwcMatch_GetWork()->unk470 = f;
    DwcMatch_SetState(2);
    if (DwcMatch_GetWork()->unke4 == 0) {
        DwcMatch_GetWork()->unke4 = (int)func_02068f04(*(void **)((char *)DwcMatch_GetWork() + 0x2ec),
            DwcMatch_GetWork()->unk2ec, DwcMatch_GetWork()->unk2f0, 0, 0x14, 1, 0, (int)func_0204a47c, 0);
    }
    if (DwcMatch_GetWork()->unke4 == 0) {
        if (func_0204aa80(5) != 0) return;
    }
    func_02048fc4(3, data_020ff8e4, 0);
    if (func_0204aa80(func_0204f034(DwcMatch_GetWork()->unk1f8)) != 0) return;
    if (FIELD(0x10) == 0) {
        func_020515a4(DwcMatch_GetWork()->unk1f8);
    }
    func_0204afc0(0);
}
