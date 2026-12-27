extern void *DwcMatch_GetWork(void);
extern void func_0204f310(int param0, int param1, int param2, int param3);
extern void DwcMatch_SetState(int state);
extern int DwcMatch_CheckBrowserResult(int code);
extern int DwcFriends_SetPresence(int id, char *a, char *b);
extern int DwcMatch_CheckGpResult(int r4);
extern int func_02051618(int x);
extern int func_0204d284(int x, int y);
extern int DwcMatch_CheckCommandResult(int a0);
typedef struct Obj Obj;
extern Obj *GsBrowser_CreateBrowser(void *self, int p1, int p2, int p3, int p4, int p5, int p6, int p7, int p8);
extern void DwcMatch_HandleBrowserEvent(int self, int event, int a2);
extern char data_020ff9c4[];
#define FIELD(o) (*(int *)((char *)DwcMatch_GetWork() + (o)))
void func_0205121c(int a0, int a1, int a2, int a3, int a4) {
    func_0204f310(3, 0, a1, a2);
    FIELD(0x46c) = a3;
    FIELD(0x470) = a4;
    *((char *)DwcMatch_GetWork() + 0x17) = 1;
    FIELD(0x20) = FIELD(0x200);
    FIELD(0xf4) = a0;
    DwcMatch_SetState(4);
    if (FIELD(0xe4) == 0) {
        FIELD(0xe4) = (int)GsBrowser_CreateBrowser(*(void **)((char *)DwcMatch_GetWork() + 0x2f4), FIELD(0x2f4), FIELD(0x2f8), 0, 20, 1, 0, (int)DwcMatch_HandleBrowserEvent, 0);
    }
    if (FIELD(0xe4) == 0) {
        if (DwcMatch_CheckBrowserResult(5) != 0) return;
    }
    if (DwcMatch_CheckGpResult(DwcFriends_SetPresence(5, data_020ff9c4, 0)) != 0) return;
    if (FIELD(0x10) == 0) {
        if (func_02051618(FIELD(0x200)) != 0) return;
    }
    if (DwcMatch_CheckCommandResult(func_0204d284(FIELD(0xf4), 0)) != 0) return;
}

