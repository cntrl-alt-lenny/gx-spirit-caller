/* func_02045d0c: a connection to another console was closed.
 *
 * mode is volatile: the original reads it again for each test (so also func_02046254,
 * func_02046a5c, func_02046ae0 and Dwc_UpdateSession). */
typedef struct Obj {
    char pad0[0x40];
    int field_40;
} Obj;

typedef struct Mgr Mgr;

typedef struct {
    char pad0[0x24];
    int state;
    char pad28[5];
    unsigned char unk2d;
    char pad2e[0x62];
    void (*callback)(int, int, int, int, int, int);
    int callbackArg;
    char pad98[0x2c9];
    unsigned char count;
    char pad362[2];
    Mgr *manager;
    unsigned char remaining;
    volatile unsigned char mode;
    unsigned char saved;
    char pad36b[0xdd];
    int entries[32];
    char pad4c8[0x15c];
    unsigned char tags[32];
    unsigned int mask;
} Context;

extern Context *gDwcControl;
extern int data_0219daf4[];
extern char data_020ff908[];

extern void Dwc_SetError(int, int);
extern int func_02046694(int code);
extern void Dwc_SetSessionState(int);
extern int DwcFriends_SetPresence(int id, char *, char *);
extern int DwcFriends_FindFriendIndex(int key);
extern int func_0204f778(int);
extern int func_0204f820(void);
extern int func_0204fa7c(int index, int count);
extern int func_0204fc9c(void *self);
extern int func_0204fcc0(int a, int b, int unused2);
extern void func_0205000c(void);
extern void func_02052398(int idx);
extern unsigned char *func_02062498(Obj *);
extern void GsNat_FreeNegotiations(void);
extern void GsReport_ReportStateChange(Mgr *);

void func_02045d0c(Obj *obj, int reason) {
    int index;
    int entry = 0;
    int code;
    int enabled;
    int action;
    int special = 0;
    unsigned char *record;
    Context *context;

    if (func_0204f778((int)obj)) return;
    switch (reason) {
    case 0:
    case 1:
        action = 0;
        break;
    case 2:
    case 3:
        action = 6;
        code = -7600;
        break;
    case 4:
        action = 9;
        code = -7601;
        break;
    }
    if (action == 0) {
        record = func_02062498(obj);
        if (!record) return;
        index = record[1];
        enabled = 1;
        if (!(gDwcControl->mask & (1 << index))) enabled = 0;
        func_02052398(index);
        if ((gDwcControl->mode == 2 && reason == 0)
            || (gDwcControl->mode == 3 && index == 0)) {
            special = 1;
        }
        entry = func_02046694(index);
        data_0219daf4[record[0]] = 0;
        gDwcControl->count--;
        gDwcControl->remaining--;
    }
    if (gDwcControl->unk2d == 0 && gDwcControl->state == 6 && enabled == 0) {
        if (gDwcControl->mode != 2) return;
        if (action != 0) return;
        func_0204f820();
        func_0204fc9c((void *)entry);
        return;
    }
    if (func_0204fcc0(action, code, entry)) return;
    if (action != 0) {
        Dwc_SetError(action, code);
        return;
    }
    if (gDwcControl->unk2d == 0 && (gDwcControl->mode == 2 || gDwcControl->mode == 3)) {
        int i = gDwcControl->count + 2;

        if (gDwcControl->entries[i] != 0) {
            gDwcControl->tags[gDwcControl->count + 1] = gDwcControl->tags[i];
            func_0204fa7c(gDwcControl->count + 1, gDwcControl->count + 3);
        }
    }
    if (gDwcControl->mode == 2) {
        if (gDwcControl->unk2d == 0) func_0204f820();
        else if (gDwcControl->count == 0) DwcFriends_SetPresence(1, data_020ff908, 0);
    } else if (gDwcControl->count == 0) {
        DwcFriends_SetPresence(1, data_020ff908, 0);
    }
    if (gDwcControl->mode == 0 || gDwcControl->mode == 1) {
        gDwcControl->saved = gDwcControl->remaining;
        GsReport_ReportStateChange(gDwcControl->manager);
    }
    context = gDwcControl;
    if (context->callback != 0 && enabled != 0) {
        int result, arg;

        enabled = reason == 0 ? 1 : 0;
        result = DwcFriends_FindFriendIndex(entry);
        arg = context->callbackArg;
        gDwcControl->callback(action, enabled, special, index, result, arg);
    }
    if (gDwcControl->unk2d == 0 && gDwcControl->mode == 2) return;
    if (gDwcControl->count != 0) return;
    GsNat_FreeNegotiations();
    func_0205000c();
    Dwc_SetSessionState(3);
}
