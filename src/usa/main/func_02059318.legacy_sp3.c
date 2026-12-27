#include <runtime/stdio.h>

typedef struct Owner Owner;
extern void func_02059ca8(char *out, int n);
extern int func_020aace8(const char *s);
extern void func_020547f4(int a0, int a1, int a2);
extern int func_0205d554(Owner **pp, void *key, void *val, void **out);
extern int Gpi_AppendString(void *context, void *buffer, char *text);
extern int Gpi_AppendInt(void *context, void *dst, int unused2);
extern char data_02100284[], data_02100328[], data_0210033c[], data_02100378[], data_02100398[], data_021003b0[], data_021003b8[], data_021003c8[], data_02100460[], data_0210046c[], data_02100478[], data_02100494[], data_0210049c[], data_021004a4[], data_021004b0[], data_021004b8[], data_021004bc[], data_021004c8[], data_021004d4[], data_0219e354[];

static inline unsigned short swapPort(unsigned short port) {
    return ((port >> 8) & 0xff) | ((port << 8) & 0xff00);
}

int func_02059318(Owner **pp, char *arg) {
    char *ctx = (char *)*pp;
    char *s;
    void *out;
    char hash[0x21];
    char buf[0x200];
    char temp[0x51];
    func_02059ca8(arg + 0x80, 0x20);
    if (arg[0x1c2]) s = arg + 0x1c2;
    else s = ctx + 0x177;
    func_020547f4((int)s, func_020aace8(s), (int)(arg + 0xa1));
    if (arg[0xc2]) s = arg + 0xc2;
    else if (ctx[0x12f]) s = ctx + 0x12f;
    else {
        sprintf(temp, data_021003b0, ctx + 0x110, ctx + 0x144);
        s = temp;
    }
    sprintf(buf, data_021003b8, arg + 0xa1, data_021003c8, s, arg + 0x80, arg, arg + 0xa1);
    func_020547f4((int)buf, func_020aace8(buf), (int)hash);
    if (*(int *)(ctx + 0x100)) {
        func_0205d554(pp, ctx + 0x110, ctx + 0x144, &out);
        if (out) {
            *(int *)(ctx + 0x19c) = ((int *)out)[1];
            *(int *)(ctx + 0x1a0) = ((int *)out)[0];
        }
    }
    Gpi_AppendString(pp, ctx + 0x1f4, data_0210049c);
    Gpi_AppendString(pp, ctx + 0x1f4, data_02100328);
    Gpi_AppendString(pp, ctx + 0x1f4, (arg + 0x80));
    if (arg[0xc2]) {
        Gpi_AppendString(pp, ctx + 0x1f4, data_021004a4);
        Gpi_AppendString(pp, ctx + 0x1f4, (arg + 0xc2));
    } else if (ctx[0x12f]) {
        Gpi_AppendString(pp, ctx + 0x1f4, data_02100398);
        Gpi_AppendString(pp, ctx + 0x1f4, (ctx + 0x12f));
    } else {
        Gpi_AppendString(pp, ctx + 0x1f4, data_021004b0);
        Gpi_AppendString(pp, ctx + 0x1f4, (ctx + 0x110));
        Gpi_AppendString(pp, ctx + 0x1f4, data_021004b8);
        Gpi_AppendString(pp, ctx + 0x1f4, (ctx + 0x144));
    }
    if (*(int *)(ctx + 0x19c)) {
        Gpi_AppendString(pp, ctx + 0x1f4, data_0210033c);
        Gpi_AppendInt(pp, ctx + 0x1f4, *(int *)(ctx + 0x19c));
    }
    if (*(int *)(ctx + 0x1a0)) {
        Gpi_AppendString(pp, ctx + 0x1f4, data_02100378);
        Gpi_AppendInt(pp, ctx + 0x1f4, *(int *)(ctx + 0x1a0));
    }
    Gpi_AppendString(pp, ctx + 0x1f4, data_021004bc);
    Gpi_AppendString(pp, ctx + 0x1f4, hash);
    if (*(int *)(ctx + 0x10c) == 1) Gpi_AppendString(pp, ctx + 0x1f4, data_021004c8);
    Gpi_AppendString(pp, ctx + 0x1f4, data_021004d4);
    Gpi_AppendInt(pp, ctx + 0x1f4, (short)swapPort(*(int *)(ctx + 0x208)));
    Gpi_AppendString(pp, ctx + 0x1f4, data_02100460);
    Gpi_AppendInt(pp, ctx + 0x1f4, *(int *)(ctx + 0x46c));
    Gpi_AppendString(pp, ctx + 0x1f4, data_0210046c);
    Gpi_AppendString(pp, ctx + 0x1f4, data_0219e354);
    Gpi_AppendString(pp, ctx + 0x1f4, data_02100478);
    Gpi_AppendInt(pp, ctx + 0x1f4, *(int *)(ctx + 0x470));
    Gpi_AppendString(pp, ctx + 0x1f4, data_02100494);
    Gpi_AppendString(pp, ctx + 0x1f4, data_02100284);
    return 0;
}
