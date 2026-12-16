typedef struct State {
    int result;
    int pad[2];
    unsigned int mode : 4;
    unsigned int rest : 28;
    unsigned int events;
    unsigned int flags : 8;
    unsigned int high : 24;
} Object;

extern char *GetSystemWork(void);
/* This caller passes kind in r0, forwarded to func_02019210 by func_02008cd4. */
extern int func_02008cd4(int kind);
extern void func_0200a19c(int a0);
extern void func_02018e00(int a0, int b);
extern int func_02018f80(void);
extern int func_02018f90(void);
extern int func_02019210(int x);
extern int func_0201942c(int id);
extern void func_020198bc(int a, unsigned int b);
extern void func_02019af4(int id, int value);
extern int func_02019ce0(int id, unsigned char *out);
extern unsigned int func_02019ea4(int id);
extern void func_0201a134(int x);
extern void func_0201bddc(char *self);
extern void func_0201c1e0(struct State *state);
extern void func_0201c224(Object *obj, int kind);
extern int func_ov000_021b3130(int a, int b, unsigned int kind, unsigned int mode);

void func_0201c2a8(Object *obj) {
    unsigned int events, kind;
    int a, b;

    GetSystemWork();
    obj->mode = 7;
    func_0201bddc((char *)obj);
    events = obj->events;
    kind = obj->flags;
    if (events == 0) {
        if (func_0201942c(kind)) {
            a = func_02018f80();
            b = func_02018f90();
            obj->result = func_ov000_021b3130(a, b, kind, 2);
        } else {
            func_0201c1e0(obj);
        }
    } else if (events & 2) {
        unsigned char values[2];
        unsigned int mask = func_02019ea4(kind);
        int choice, mode;

        func_02019ce0(kind, values);
        choice = (mask & 1) ? 1 : 2;
        if (func_02019210(kind) == 5) {
            mode = (choice & 1) ? 12 : 13;
        } else {
            mode = values[choice - 1] >= 16 ? 7 : 6;
        }
        func_02019af4(kind, choice);
        a = func_02018f80();
        b = func_02018f90();
        obj->result = func_ov000_021b3130(a, b, kind, mode);
    } else if (events & 4) {
        a = func_02018f80();
        b = func_02018f90();
        obj->result = func_ov000_021b3130(a, b, kind, 8);
        func_02018e00(kind, 1);
        func_0200a19c(kind);
    } else if (events & 8) {
        func_02008cd4(kind);
        func_020198bc(kind, 1);
        a = func_02018f80();
        b = func_02018f90();
        obj->result = func_ov000_021b3130(a, b, kind, 9);
    } else if (events & 0x10) {
        func_0201c224(obj, kind);
    } else if (events & 0x20) {
        func_0201a134(kind);
        a = func_02018f80();
        b = func_02018f90();
        obj->result = func_ov000_021b3130(a, b, kind, 14);
    }
}
