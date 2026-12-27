extern void *DwcMatch_GetWork(void);
typedef struct { char data[0x800]; int len; } sbuf_02067294_t;
extern void GsReport_AppendString(sbuf_02067294_t *b, char *s);
extern void GsReport_AppendInt(int a0, int a1);
extern unsigned char data_0219dcb4[];
extern unsigned char data_0219dcb5[];
extern unsigned char data_0219dcbc[];

void func_0204a024(int code, int out)
{
    int index;
    switch (code) {
    case 8:
        GsReport_AppendInt(out, *(unsigned char *)((char *)DwcMatch_GetWork() + 0x14));
        return;
    case 10:
        GsReport_AppendInt(out, *(unsigned char *)((char *)DwcMatch_GetWork() + 0x16));
        return;
    case 50:
        GsReport_AppendInt(out, *(int *)((char *)DwcMatch_GetWork() + 0x200));
        return;
    case 51:
        GsReport_AppendInt(out, *(unsigned char *)((char *)DwcMatch_GetWork() + 0x15));
        return;
    case 52:
        GsReport_AppendInt(out, *(int *)((char *)DwcMatch_GetWork() + 0x20));
        return;
    case 53:
        GsReport_AppendInt(out, 3);
        return;
    case 54:
        GsReport_AppendInt(out, 1);
        return;
    }
    index = code - 100;
    if (index < 0) return;
    if (index >= 154) return;
    index *= 12;
    if (data_0219dcb4[index] == 0) return;
    if (data_0219dcb5[index] != 0) {
        GsReport_AppendString((sbuf_02067294_t *)out, *(char **)(data_0219dcbc + index));
    } else {
        GsReport_AppendInt(out, *(int *)*(char **)(data_0219dcbc + index));
    }
}

