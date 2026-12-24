typedef struct {
    char _pad0[0x100];
    int x100;
} Conn;

typedef struct {
    char _pad0[0x10];
    int buf;
    int refs;
} Entry;

struct S02057730_A0;
struct S02057730_A1;

extern int func_0205d648(void **pp, int val, int *out);
extern void func_0205ff4c(void *p, char *msg);
extern int func_020576bc(struct S02057730_A0 *a0, struct S02057730_A1 *a1);
extern int func_02045364(int a);
extern int func_0205d44c(void *self);
extern int func_0205d600(int **p, Entry *e);
extern char data_020ffe84[];

int func_020569e4(Conn **pp, int key) {
    Conn *c = *pp;
    Entry *e;
    int r;

    if (func_0205d648((void **)pp, key, (int *)&e) == 0) {
        func_0205ff4c(pp, data_020ffe84);
        return 2;
    }
    if (e->buf == 0) {
        func_0205ff4c(pp, data_020ffe84);
        return 2;
    }
    r = func_020576bc((struct S02057730_A0 *)pp, (struct S02057730_A1 *)e);
    if (r != 0) {
        return r;
    }
    e->refs--;
    if (c->x100 == 0 && e->refs <= 0) {
        func_02045364(e->buf);
        e->buf = 0;
        if (func_0205d44c(e) != 0) {
            func_0205d600((int **)pp, e);
        }
    }
    return 0;
}
