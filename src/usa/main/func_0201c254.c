typedef struct State {
    void *result;
    int pad[2];
    unsigned int mode : 4;
    unsigned int rest : 28;
    unsigned int events;
    unsigned int flags : 8;
    unsigned int high : 24;
} Object;

extern char *GetSystemWork(void);
/* This caller passes kind in r0, forwarded to func_020191dc by func_02008cb8. */
extern int func_02008cb8(int kind);
extern void func_0200a180(int a0);
extern void func_02018dcc(int a0, int b);
extern int func_02018f4c(void);
extern int func_02018f5c(void);
extern int func_020191dc(int x);
extern int func_020193f8(int id);
extern void func_02019888(int a, unsigned int b);
extern void func_02019ac0(int id, int value);
extern int func_02019cac(int id, unsigned char *out);
extern unsigned int func_02019e70(int id);
extern void func_0201a100(int x);
extern void func_0201bd9c(char *self);
extern void func_0201c18c(struct State *state);
extern void func_0201c1d0(Object *obj, int kind);
extern void *func_ov000_021b3044(int a, int b, int kind, int mode);

void func_0201c254(Object *obj) {
    unsigned int events, kind;
    int a, b;

    GetSystemWork();
    obj->mode = 7;
    func_0201bd9c((char *)obj);
    events = obj->events;
    kind = obj->flags;
    if (events == 0) {
        if (func_020193f8(kind)) {
            a = func_02018f4c();
            b = func_02018f5c();
            obj->result = func_ov000_021b3044(a, b, kind, 2);
        } else {
            func_0201c18c(obj);
        }
    } else if (events & 2) {
        unsigned char values[2];
        unsigned int mask = func_02019e70(kind);
        int choice, mode;

        func_02019cac(kind, values);
        choice = (mask & 1) ? 1 : 2;
        if (func_020191dc(kind) == 5) {
            mode = (choice & 1) ? 12 : 13;
        } else {
            mode = values[choice - 1] >= 16 ? 7 : 6;
        }
        func_02019ac0(kind, choice);
        a = func_02018f4c();
        b = func_02018f5c();
        obj->result = func_ov000_021b3044(a, b, kind, mode);
    } else if (events & 4) {
        a = func_02018f4c();
        b = func_02018f5c();
        obj->result = func_ov000_021b3044(a, b, kind, 8);
        func_02018dcc(kind, 1);
        func_0200a180(kind);
    } else if (events & 8) {
        func_02008cb8(kind);
        func_02019888(kind, 1);
        a = func_02018f4c();
        b = func_02018f5c();
        obj->result = func_ov000_021b3044(a, b, kind, 9);
    } else if (events & 0x10) {
        func_0201c1d0(obj, kind);
    } else if (events & 0x20) {
        func_0201a100(kind);
        a = func_02018f4c();
        b = func_02018f5c();
        obj->result = func_ov000_021b3044(a, b, kind, 14);
    }
}
