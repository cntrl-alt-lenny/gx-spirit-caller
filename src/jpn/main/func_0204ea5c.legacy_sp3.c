#include "../game/match_record.h"

extern int func_0204e944(int, int, int, const int *, int);
/* The caller consumes r0, although the existing C definition declares void. */
extern int func_0204e8a0(void *, int, void *, char *);
extern int OS_SNPrintf(char *, int, const char *, ...);
extern void func_02094688(const void *, void *, int);
/* Copy32's existing definition has a void parameter list; the machine routine takes three arguments. */
extern void Copy32(const void *, void *, int);
extern unsigned long long OS_GetTick(void);
extern char data_020ff888[];
extern char data_020ff908[];
int func_0204ea5c(unsigned char type, void *arg1, int arg2, int arg3, const int *values, int count) {
    char buffer[0x200];
    char temp[0x10];
    int result;
    int length = 0;
    int i;
    if (DwcMatch_GetWork()->mode == 0 ||
        ((DwcMatch_GetWork()->mode == 3 ||
          DwcMatch_GetWork()->unk19e != 0) && type == 6)) {
        result = func_0204e944(type, arg2, arg3, values, count);
    } else {
        if (values != 0 && count != 0) {
            length = OS_SNPrintf(buffer, 0x200, data_020ff888, values[0]);
            for (i = 1; i < count; i++) {
                int n = OS_SNPrintf(temp, 0x10, data_020ff908, values[i]);
                func_02094688(temp, buffer + length, n);
                length += n;
            }
        }
        buffer[length] = 0;
        result = func_0204e8a0(DwcMatch_GetWork()->unk0, type, arg1, buffer);
    }
    if (type == 2 || type == 6 || (unsigned char)(type + 0xf8) <= 1) {
        MatchRecord *g;
        DwcMatch_GetWork()->unk3c4 = type;
        DwcMatch_GetWork()->unk3c6 = arg3;
        DwcMatch_GetWork()->unk3c8 = arg2;
        DwcMatch_GetWork()->unk44c = arg1;
        DwcMatch_GetWork()->unk450 = count;
        g = DwcMatch_GetWork();
        g->unk454 = OS_GetTick();
        if (values != 0 && count != 0) {
            void *dest = (char *)DwcMatch_GetWork() + 0x3cc;
            Copy32(values, dest, count * 4);
        }
    }
    return result;
}
