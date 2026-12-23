typedef struct {
    char pad0[0x198];
    int value;
    char pad19c[0x58];
    char buffer[0x23c];
} Context;

extern void func_0206043c(char *dst, char *src, int n);
extern void func_02057fc4(void *a0, void *a1, int unused2);
extern int func_02057ffc(void *ctx, void *buf, char *s);
extern char data_020fff0c[];
extern char data_020ffea4[];
extern char data_020fff14[];
extern char data_020fff18[];
extern char data_020ffec0[];

int func_02056bc0(Context **pp, int a1, int a2, char *src) {
    char buf[0xdb4];
    Context *p = *pp;
    func_0206043c(buf, src, 0xdad);
    func_02057ffc(pp, p->buffer, data_020fff0c);
    func_02057fc4(pp, p->buffer, a2);
    func_02057ffc(pp, p->buffer, data_020ffea4);
    func_02057fc4(pp, p->buffer, p->value);
    func_02057ffc(pp, p->buffer, data_020fff14);
    func_02057fc4(pp, p->buffer, a1);
    func_02057ffc(pp, p->buffer, data_020fff18);
    func_02057ffc(pp, p->buffer, buf);
    func_02057ffc(pp, p->buffer, data_020ffec0);
    return 0;
}
