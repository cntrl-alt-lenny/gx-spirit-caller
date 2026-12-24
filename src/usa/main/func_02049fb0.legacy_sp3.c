#include "../game/match_record.h"

typedef struct { char data[0x800]; int len; } sbuf_02067294_t;
extern void func_02067220(sbuf_02067294_t *b, char *s);
extern void func_02067280(int a0, int a1);
extern unsigned char data_0219dbd4[];
extern unsigned char data_0219dbd5[];
extern unsigned char data_0219dbdc[];

void func_02049fb0(int code, int out)
{
    int index;
    switch (code) {
    case 8:
        func_02067280(out, DwcMatch_GetWork()->unk14);
        return;
    case 10:
        func_02067280(out, DwcMatch_GetWork()->unk16);
        return;
    case 50:
        func_02067280(out, DwcMatch_GetWork()->unk1f8);
        return;
    case 51:
        func_02067280(out, DwcMatch_GetWork()->mode);
        return;
    case 52:
        func_02067280(out, DwcMatch_GetWork()->unk20);
        return;
    case 53:
        func_02067280(out, 3);
        return;
    case 54:
        func_02067280(out, 1);
        return;
    }
    index = code - 100;
    if (index < 0) return;
    if (index >= 154) return;
    index *= 12;
    if (data_0219dbd4[index] == 0) return;
    if (data_0219dbd5[index] != 0) {
        func_02067220((sbuf_02067294_t *)out, *(char **)(data_0219dbdc + index));
    } else {
        func_02067280(out, *(int *)*(char **)(data_0219dbdc + index));
    }
}
