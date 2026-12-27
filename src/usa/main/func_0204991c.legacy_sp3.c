#include "../game/match_record.h"

extern void DwcMatch_SetState(int);
extern int func_0204989c(int);
extern int func_0204a848(int);
extern int func_0204a8ec(int);
extern int func_0204a93c(int);
extern int func_0204cae0(int);
extern int func_0204cbac(int);
extern int func_0204ec1c(void *);
extern int func_0206258c(int, void *, char *, char *, int, int, int, int);
extern char *func_02064f10(unsigned int, int, char *);
extern int OS_SNPrintf(char *, unsigned int, const char *, ...);
extern long long OS_GetTick(void);
extern char data_020ff888[];
typedef struct { unsigned char kind, count; unsigned short port; unsigned int addr; int active; } Info;
typedef struct { char pad[0x208]; unsigned int addr[32]; unsigned short port[32]; } Table;
typedef struct { char pad[0xf4]; int entries[32]; } Entries;
void DwcMatch_HandleNatResult(int code, int unused, Info *info, Info *self) {
    int index;
    char buf[12];
    if (DwcMatch_GetWork()->state != 6 && DwcMatch_GetWork()->state != 11) return;
    if (self == 0) return;
    if (code == 0) {
        self->active = 0;
        DwcMatch_GetWork()->unk14++;
        index = DwcMatch_GetWork()->unk14;
        if (self->kind != 0) {
            unsigned short port;
            void *ctx;
            void *base;
            char *address;
            int result;
            ((Table *)DwcMatch_GetWork())->addr[index] = info->addr;
            port = info->port;
            DwcMatch_GetWork()->unk288[index] = ((port >> 8) & 0xff) | ((port << 8) & 0xff00);
            DwcMatch_GetWork()->unk174 = 0;
            DwcMatch_GetWork()->unk178 = 0;
            ctx = DwcMatch_GetWork();
            *(int *)((char *)ctx + 0x17c) = 0;
            *(int *)((char *)ctx + 0x180) = 0;
            if (DwcMatch_GetWork()->state == 11) DwcMatch_SetState(12);
            else DwcMatch_SetState(7);
            DwcMatch_GetWork()->unkc = 0;
            OS_SNPrintf(buf, 12, data_020ff888, DwcMatch_GetWork()->unk1f8);
            ctx = DwcMatch_GetWork();
            base = DwcMatch_GetWork();
            address = func_02064f10(((Table *)base)->addr[index], DwcMatch_GetWork()->unk288[index], 0);
            result = func_0206258c(**(int **)((char *)ctx + 4), 0, address, buf, -1, 5000, DwcMatch_GetWork()->unk8, 0);
            if (result == 1) { func_0204a848(result); return; }
            if (result == 0) return;
            if (func_0204cbac(DwcMatch_GetWork()->unkf4[index]) == 0) return;
        } else {
            void *ctx;
            long long time;
            if (info != 0) {
                unsigned short port;
                index = index - 1;
                ((Table *)DwcMatch_GetWork())->addr[index] = info->addr;
                port = info->port;
                DwcMatch_GetWork()->unk288[index] = ((port >> 8) & 0xff) | ((port << 8) & 0xff00);
            }
            ctx = DwcMatch_GetWork();
            time = OS_GetTick();
            *(long long *)((char *)ctx + 0x184) = time;
            DwcMatch_SetState(7);
        }
    } else {
        int result;
        if (self->active == 0) return;
        result = func_0204a8ec(code);
        if (result != 2 && result != 1) return;
        if (self->kind == 0) {
            if (result == 1 || (result == 2 && self->count >= 1)) {
                void *ctx;
                self->active = 0;
                if (func_0204989c(0) == 0) return;
                ctx = DwcMatch_GetWork();
                if (func_0204cae0(((Entries *)ctx)->entries[DwcMatch_GetWork()->count]) == 0) return;
            } else {
                self->count++;
                if (func_0204a93c(func_0204ec1c(self)) == 0) return;
            }
        } else {
            void *ctx = DwcMatch_GetWork();
            long long time = OS_GetTick();
            *(long long *)((char *)ctx + 0x17c) = time;
            if (result == 1 || (result == 2 && DwcMatch_GetWork()->unk174 >= 1)) {
                self->active = 0;
                if (DwcMatch_GetWork()->mode == 3 || DwcMatch_GetWork()->mode == 2) {
                    if (func_0204989c(1) == 0) return;
                } else {
                    if (func_0204989c(0) == 0) return;
                }
                DwcMatch_GetWork()->unk174 = 0;
                DwcMatch_GetWork()->unk178 = 0;
                ctx = DwcMatch_GetWork();
                *(int *)((char *)ctx + 0x17c) = 0;
                *(int *)((char *)ctx + 0x180) = 0;
                ctx = DwcMatch_GetWork();
                if (func_0204cbac(((Entries *)ctx)->entries[DwcMatch_GetWork()->count + 1]) == 0) return;
            }
        }
    }
}
