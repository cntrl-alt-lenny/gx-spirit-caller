#include <runtime/stdio.h>

typedef struct Owner Owner;
extern void func_02059d1c(char *out, int n);
extern int func_020aaddc(const char *s);
extern void func_02054868(int a0, int a1, int a2);
extern int func_0205d5c8(Owner **pp, void *key, void *val, void **out);
extern int Gpi_AppendString(void *context, void *buffer, char *text);
extern int Gpi_AppendInt(void *context, void *dst, int unused2);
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
        sprintf(temp, data_02100490, ctx + 0x110, ctx + 0x144);
        s = temp;
    }
    sprintf(buf, data_02100498, arg + 0xa1, data_021004a8, s, arg + 0x80, arg, arg + 0xa1);
    func_02054868((int)buf, func_020aaddc(buf), (int)hash);
    if (*(int *)(ctx + 0x100)) {
        func_0205d5c8(pp, ctx + 0x110, ctx + 0x144, &out);
        if (out) {
            *(int *)(ctx + 0x19c) = ((int *)out)[1];
            *(int *)(ctx + 0x1a0) = ((int *)out)[0];
        }
    }
    Gpi_AppendString(pp, ctx + 0x1f4, data_0210057c);
    Gpi_AppendString(pp, ctx + 0x1f4, data_02100408);
    Gpi_AppendString(pp, ctx + 0x1f4, (arg + 0x80));
    if (arg[0xc2]) {
        Gpi_AppendString(pp, ctx + 0x1f4, data_02100584);
        Gpi_AppendString(pp, ctx + 0x1f4, (arg + 0xc2));
    } else if (ctx[0x12f]) {
        Gpi_AppendString(pp, ctx + 0x1f4, data_02100478);
        Gpi_AppendString(pp, ctx + 0x1f4, (ctx + 0x12f));
    } else {
        Gpi_AppendString(pp, ctx + 0x1f4, data_02100590);
        Gpi_AppendString(pp, ctx + 0x1f4, (ctx + 0x110));
        Gpi_AppendString(pp, ctx + 0x1f4, data_02100598);
        Gpi_AppendString(pp, ctx + 0x1f4, (ctx + 0x144));
    }
    if (*(int *)(ctx + 0x19c)) {
        Gpi_AppendString(pp, ctx + 0x1f4, data_0210041c);
        Gpi_AppendInt(pp, ctx + 0x1f4, *(int *)(ctx + 0x19c));
    }
    if (*(int *)(ctx + 0x1a0)) {
        Gpi_AppendString(pp, ctx + 0x1f4, data_02100458);
        Gpi_AppendInt(pp, ctx + 0x1f4, *(int *)(ctx + 0x1a0));
    }
    Gpi_AppendString(pp, ctx + 0x1f4, data_0210059c);
    Gpi_AppendString(pp, ctx + 0x1f4, hash);
    if (*(int *)(ctx + 0x10c) == 1) Gpi_AppendString(pp, ctx + 0x1f4, data_021005a8);
    Gpi_AppendString(pp, ctx + 0x1f4, data_021005b4);
    Gpi_AppendInt(pp, ctx + 0x1f4, (short)swapPort(*(int *)(ctx + 0x208)));
    Gpi_AppendString(pp, ctx + 0x1f4, data_02100540);
    Gpi_AppendInt(pp, ctx + 0x1f4, *(int *)(ctx + 0x46c));
    Gpi_AppendString(pp, ctx + 0x1f4, data_0210054c);
    Gpi_AppendString(pp, ctx + 0x1f4, data_0219e434);
    Gpi_AppendString(pp, ctx + 0x1f4, data_02100558);
    Gpi_AppendInt(pp, ctx + 0x1f4, *(int *)(ctx + 0x470));
    Gpi_AppendString(pp, ctx + 0x1f4, data_02100574);
    Gpi_AppendString(pp, ctx + 0x1f4, data_02100364);
    return 0;
}
