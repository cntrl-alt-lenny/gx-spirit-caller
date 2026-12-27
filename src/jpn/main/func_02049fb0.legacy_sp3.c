#include "../game/match_record.h"

typedef struct { char data[0x800]; int len; } sbuf_02067294_t;
extern void GsReport_AppendString(sbuf_02067294_t *b, char *s);
extern void GsReport_AppendInt(int a0, int a1);
extern unsigned char data_0219dbd4[];
extern unsigned char data_0219dbd5[];
extern unsigned char data_0219dbdc[];

void func_02049fb0(int code, int out)
{
    int index;
    switch (code) {
    case 8:
        GsReport_AppendInt(out, DwcMatch_GetWork()->unk14);
        return;
    case 10:
        GsReport_AppendInt(out, DwcMatch_GetWork()->unk16);
        return;
    case 50:
        GsReport_AppendInt(out, DwcMatch_GetWork()->unk1f8);
        return;
    case 51:
        GsReport_AppendInt(out, DwcMatch_GetWork()->mode);
        return;
    case 52:
        GsReport_AppendInt(out, DwcMatch_GetWork()->unk20);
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
    if (data_0219dbd4[index] == 0) return;
    if (data_0219dbd5[index] != 0) {
        GsReport_AppendString((sbuf_02067294_t *)out, *(char **)(data_0219dbdc + index));
    } else {
        GsReport_AppendInt(out, *(int *)*(char **)(data_0219dbdc + index));
    }
}
