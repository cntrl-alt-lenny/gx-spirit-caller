typedef struct Owner Owner;
extern void func_02059d1c(char *out, int n);
extern int func_020aaddc(const char *s);
extern void func_02054868(int a0, int a1, int a2);
extern int func_0205d5c8(Owner **pp, void *key, void *val, void **out);
extern int func_02058070(void *ctx, void *buf, char *s);
extern void func_02058038(void *a0, void *a1, int unused2);
extern int func_020a978c(char *dst, const char *fmt, ...);
extern char data_02100364[], data_02100408[], data_0210041c[], data_02100458[], data_02100478[], data_02100490[], data_02100498[], data_021004a8[], data_02100540[], data_0210054c[], data_02100558[], data_02100574[], data_0210057c[], data_02100584[], data_02100590[], data_02100598[], data_0210059c[], data_021005a8[], data_021005b4[], data_0219e434[];

static inline unsigned short swapPort(unsigned short port) {
    return ((port >> 8) & 0xff) | ((port << 8) & 0xff00);
}

int func_0205938c(Owner **pp, char *arg) {
    char *ctx = (char *)*pp;
    char *s;
    void *out;
    char hash[0x21];
    char buf[0x200];
    char temp[0x51];
    func_02059d1c(arg + 0x80, 0x20);
    if (arg[0x1c2]) s = arg + 0x1c2;
    else s = ctx + 0x177;
    func_02054868((int)s, func_020aaddc(s), (int)(arg + 0xa1));
    if (arg[0xc2]) s = arg + 0xc2;
    else if (ctx[0x12f]) s = ctx + 0x12f;
    else {
        func_020a978c(temp, data_02100490, ctx + 0x110, ctx + 0x144);
        s = temp;
    }
    func_020a978c(buf, data_02100498, arg + 0xa1, data_021004a8, s, arg + 0x80, arg, arg + 0xa1);
    func_02054868((int)buf, func_020aaddc(buf), (int)hash);
    if (*(int *)(ctx + 0x100)) {
        func_0205d5c8(pp, ctx + 0x110, ctx + 0x144, &out);
        if (out) {
            *(int *)(ctx + 0x19c) = ((int *)out)[1];
            *(int *)(ctx + 0x1a0) = ((int *)out)[0];
        }
    }
    func_02058070(pp, ctx + 0x1f4, data_0210057c);
    func_02058070(pp, ctx + 0x1f4, data_02100408);
    func_02058070(pp, ctx + 0x1f4, (arg + 0x80));
    if (arg[0xc2]) {
        func_02058070(pp, ctx + 0x1f4, data_02100584);
        func_02058070(pp, ctx + 0x1f4, (arg + 0xc2));
    } else if (ctx[0x12f]) {
        func_02058070(pp, ctx + 0x1f4, data_02100478);
        func_02058070(pp, ctx + 0x1f4, (ctx + 0x12f));
    } else {
        func_02058070(pp, ctx + 0x1f4, data_02100590);
        func_02058070(pp, ctx + 0x1f4, (ctx + 0x110));
        func_02058070(pp, ctx + 0x1f4, data_02100598);
        func_02058070(pp, ctx + 0x1f4, (ctx + 0x144));
    }
    if (*(int *)(ctx + 0x19c)) {
        func_02058070(pp, ctx + 0x1f4, data_0210041c);
        func_02058038(pp, ctx + 0x1f4, *(int *)(ctx + 0x19c));
    }
    if (*(int *)(ctx + 0x1a0)) {
        func_02058070(pp, ctx + 0x1f4, data_02100458);
        func_02058038(pp, ctx + 0x1f4, *(int *)(ctx + 0x1a0));
    }
    func_02058070(pp, ctx + 0x1f4, data_0210059c);
    func_02058070(pp, ctx + 0x1f4, hash);
    if (*(int *)(ctx + 0x10c) == 1) func_02058070(pp, ctx + 0x1f4, data_021005a8);
    func_02058070(pp, ctx + 0x1f4, data_021005b4);
    func_02058038(pp, ctx + 0x1f4, (short)swapPort(*(int *)(ctx + 0x208)));
    func_02058070(pp, ctx + 0x1f4, data_02100540);
    func_02058038(pp, ctx + 0x1f4, *(int *)(ctx + 0x46c));
    func_02058070(pp, ctx + 0x1f4, data_0210054c);
    func_02058070(pp, ctx + 0x1f4, data_0219e434);
    func_02058070(pp, ctx + 0x1f4, data_02100558);
    func_02058038(pp, ctx + 0x1f4, *(int *)(ctx + 0x470));
    func_02058070(pp, ctx + 0x1f4, data_02100574);
    func_02058070(pp, ctx + 0x1f4, data_02100364);
    return 0;
}
