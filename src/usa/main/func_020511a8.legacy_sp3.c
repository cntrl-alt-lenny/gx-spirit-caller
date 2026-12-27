#include "../game/match_record.h"

extern void func_0204f29c(int param0, int param1, int param2, int param3);
extern void DwcMatch_SetState(int x);
extern int DwcMatch_CheckBrowserResult(int code);
extern int DwcFriends_SetPresence(int id, char *a, char *b);
extern int DwcMatch_CheckGpResult(int r4);
extern int func_020515a4(int x);
extern int func_0204d210(int x, int y);
/* The existing C definition says void; this caller tests its r0 result. */
extern int DwcMatch_CheckCommandResult(int a0);
typedef struct Obj Obj;
extern Obj *GsBrowser_CreateBrowser(void *self, int p1, int p2, int p3, int p4, int p5, int p6, int p7, int p8);
extern void func_0204a47c(int a0, int a1, int a2);
extern char data_020ff8e4[];
#define FIELD(o) (*(int *)((char *)DwcMatch_GetWork() + (o)))
void func_020511a8(int a0, int a1, int a2, int a3, int a4) {
    func_0204f29c(3, 0, a1, a2);
    FIELD(0x464) = a3;
    DwcMatch_GetWork()->unk468 = a4;
    *((char *)DwcMatch_GetWork() + 0x17) = 1;
    DwcMatch_GetWork()->unk20 = DwcMatch_GetWork()->unk1f8;
    DwcMatch_GetWork()->unkf4[0] = a0;
    DwcMatch_SetState(4);
    if (DwcMatch_GetWork()->unke4 == 0) {
        DwcMatch_GetWork()->unke4 = (int)GsBrowser_CreateBrowser(*(void **)((char *)DwcMatch_GetWork() + 0x2ec), DwcMatch_GetWork()->unk2ec, DwcMatch_GetWork()->unk2f0, 0, 20, 1, 0, (int)func_0204a47c, 0);
    }
    if (DwcMatch_GetWork()->unke4 == 0) {
        if (DwcMatch_CheckBrowserResult(5) != 0) return;
    }
    if (DwcMatch_CheckGpResult(DwcFriends_SetPresence(5, data_020ff8e4, 0)) != 0) return;
    if (FIELD(0x10) == 0) {
        if (func_020515a4(DwcMatch_GetWork()->unk1f8) != 0) return;
    }
    if (DwcMatch_CheckCommandResult(func_0204d210(DwcMatch_GetWork()->unkf4[0], 0)) != 0) return;
}
