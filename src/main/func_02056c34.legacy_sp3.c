typedef struct {
    char pad0[0x198];
    int value;
    char pad19c[0x58];
    char buffer[0x23c];
} Context;

extern void func_020604b0(char *dst, char *src, int n);
extern void func_02058038(void *a0, void *a1, int unused2);
extern int func_02058070(void *ctx, void *buf, char *s);
extern char data_020fffec[];
extern char data_020fff84[];
extern char data_020ffff4[];
extern char data_020ffff8[];
extern char data_020fffa0[];

int func_02056c34(Context **pp, int a1, int a2, char *src) {
    char buf[0xdb4];
    Context *p = *pp;
    func_020604b0(buf, src, 0xdad);
    func_02058070(pp, p->buffer, data_020fffec);
    func_02058038(pp, p->buffer, a2);
    func_02058070(pp, p->buffer, data_020fff84);
    func_02058038(pp, p->buffer, p->value);
    func_02058070(pp, p->buffer, data_020ffff4);
    func_02058038(pp, p->buffer, a1);
    func_02058070(pp, p->buffer, data_020ffff8);
    func_02058070(pp, p->buffer, buf);
    func_02058070(pp, p->buffer, data_020fffa0);
    return 0;
}
