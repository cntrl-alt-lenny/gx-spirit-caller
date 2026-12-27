typedef struct Obj Obj;
extern char *data_0219dc90;
extern char data_020ffa90[];
extern char data_020ff9c4[];

extern void Dwc_FreeMemory(int, void *, int);
extern void *func_020454cc(int, int);
extern int func_0204f040(char *buf, int pid, int players, int type);
extern int func_020aaddc(const char *);
extern void DwcMatch_Fail(int kind, int detail);
extern void func_02094688(const void *, void *, int);
extern void func_0204f310(int, int, int, int);
extern void *DwcMatch_GetWork(void);
extern void DwcMatch_SetState(int state);
extern Obj *GsBrowser_CreateBrowser(void *self, int, int, int, int, int, int, int, int);
extern int DwcMatch_CheckBrowserResult(int code);
extern int DwcFriends_SetPresence(int id, char *, char *);
extern int DwcMatch_QueryServers(int);
extern int func_02051618(int);
extern void func_0204b034(int keep_start);
extern void DwcMatch_HandleBrowserEvent(void *self, int event, int);

#define FIELD(o) (*(int *)((char *)DwcMatch_GetWork() + (o)))

void func_0205142c(int a, void *b, int c, int d, int e, int f) {
    char buf[0x100];
    char *old = data_0219dc90;
    int n;

    if (old != 0) {
        Dwc_FreeMemory(4, old, 0);
        data_0219dc90 = 0;
    }
    if (b != 0) {
        n = func_0204f040(buf, -1, 0x20, 3);
        n = 0x100 - n - func_020aaddc(data_020ffa90);
        data_0219dc90 = func_020454cc(4, n);
        if (data_0219dc90 == 0) {
            DwcMatch_Fail(9, -0x13881);
            return;
        }
        func_02094688(b, data_0219dc90, n);
        (data_0219dc90 + n)[-1] = 0;
    }
    func_0204f310(0, a, c, d);
    FIELD(0x474) = e;
    FIELD(0x478) = f;
    DwcMatch_SetState(2);
    if (FIELD(0xe4) == 0) {
        FIELD(0xe4) = (int)GsBrowser_CreateBrowser(*(void **)((char *)DwcMatch_GetWork() + 0x2f4),
            FIELD(0x2f4), FIELD(0x2f8), 0, 0x14, 1, 0, (int)DwcMatch_HandleBrowserEvent, 0);
    }
    if (FIELD(0xe4) == 0) {
        if (DwcMatch_CheckBrowserResult(5) != 0) return;
    }
    DwcFriends_SetPresence(3, data_020ff9c4, 0);
    if (DwcMatch_CheckBrowserResult(DwcMatch_QueryServers(FIELD(0x200))) != 0) return;
    if (FIELD(0x10) == 0) {
        func_02051618(FIELD(0x200));
    }
    func_0204b034(0);
}
