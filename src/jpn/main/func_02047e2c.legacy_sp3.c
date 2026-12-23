typedef struct { char pad[0x108]; int x108; char pad10c[0xcc]; int x1d8; } Conn;
typedef struct { int words[0x81]; } Result;
typedef void (*ResultCb)(Conn **pp, Result *res, void *user);
typedef struct { char pad[0x1c]; void *value; } Obj;
typedef struct {
    int f0, state, f8, fc, f10;
    void (*callback)(int, void *, int);
    int arg;
    Obj *obj;
    char pad[0x10];
    int active;
} State;
extern State *data_0219db98;
extern char data_020ff840[];
extern int func_02046880(void);
extern void func_020477bc(Conn **pp, Result *res, void *user);
extern int func_02047f44(int param);
extern void func_02048040(int a0, int a1);
extern int func_02048fc4(int id, char *a, char *b);
extern int func_020515a4(void *value);
extern int func_02055bfc(Conn **pp, void *buf, int a2, int a3, ResultCb cb, void *user);
void func_02047e2c(Conn **pp, Result *res, void *user) {
    data_0219db98->active = 0;
    if (res->words[0] == 0) {
        if (data_0219db98->state == 2) {
            if (data_0219db98->obj->value == (void *)res->words[1]) {
                data_0219db98->state = 5;
                if (func_02047f44(func_02048fc4(1, data_020ff840, 0))) return;
                data_0219db98->callback(0, (void *)res->words[1], data_0219db98->arg);
                if (func_02046880()) return;
                if (func_020515a4((void *)res->words[1])) return;
            } else {
                func_02048040(6, (int)0xffff15a0);
            }
        } else if (data_0219db98->state == 3) {
            if (func_02047f44(func_02055bfc(pp, (void *)res->words[1], 0, 0, func_020477bc, 0))) return;
        }
    } else {
        func_02047f44(res->words[0]);
    }
}
