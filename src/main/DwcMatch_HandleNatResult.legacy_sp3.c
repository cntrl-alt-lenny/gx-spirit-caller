#include <nitro/os_format.h>
#include <nitro/os_time.h>

extern void *DwcMatch_GetWork(void);
extern void DwcMatch_SetState(int state);
extern int func_02049910(int);
extern int func_0204a8bc(int code);
extern int func_0204a960(int code);
extern int func_0204a9b0(int code);
extern int func_0204cb54(int);
extern int func_0204cc20(int);
extern int func_0204ec90(void *self);
extern int func_02062600(void *, void *out, char *name, char *, int, int, void *, int wait);
extern char *func_02064f84(unsigned int addr, int port, char *buf);
extern char data_020ff968[];
#define B(o) (*(unsigned char *)((char *)DwcMatch_GetWork() + (o)))
#define W(o) (*(int *)((char *)DwcMatch_GetWork() + (o)))
typedef struct { unsigned char kind, count; unsigned short port; unsigned int addr; int active; } Info;
typedef struct { char pad[0x210]; unsigned int addr[32]; unsigned short port[32]; } Table;
typedef struct { char pad[0xf4]; int entries[32]; } Entries;
void DwcMatch_HandleNatResult(int code, int unused, Info *info, Info *self) {
    int index;
    char buf[12];
    if (W(0x1a0) != 6 && W(0x1a0) != 11) return;
    if (self == 0) return;
    if (code == 0) {
        self->active = 0;
        B(0x14)++;
        index = B(0x14);
        if (self->kind != 0) {
            unsigned short port;
            void *ctx;
            void *base;
            char *address;
            int result;
            ((Table *)DwcMatch_GetWork())->addr[index] = info->addr;
            port = info->port;
            ((Table *)DwcMatch_GetWork())->port[index] = ((port >> 8) & 0xff) | ((port << 8) & 0xff00);
            B(0x17c) = 0;
            W(0x180) = 0;
            ctx = DwcMatch_GetWork();
            *(int *)((char *)ctx + 0x184) = 0;
            *(int *)((char *)ctx + 0x188) = 0;
            if (W(0x1a0) == 11) DwcMatch_SetState(12);
            else DwcMatch_SetState(7);
            B(0xc) = 0;
            OS_SNPrintf(buf, 12, data_020ff968, W(0x200));
            ctx = DwcMatch_GetWork();
            base = DwcMatch_GetWork();
            address = func_02064f84(((Table *)base)->addr[index], ((Table *)DwcMatch_GetWork())->port[index], 0);
            result = func_02062600(**(void ***)((char *)ctx + 4), 0, address, buf,
                                   -1, 5000, *(void **)((char *)DwcMatch_GetWork() + 8), 0);
            if (result == 1) { func_0204a8bc(result); return; }
            if (result == 0) return;
            if (func_0204cc20(((Entries *)DwcMatch_GetWork())->entries[index]) == 0) return;
        } else {
            void *ctx;
            long long time;
            if (info != 0) {
                unsigned short port;
                index = index - 1;
                ((Table *)DwcMatch_GetWork())->addr[index] = info->addr;
                port = info->port;
                ((Table *)DwcMatch_GetWork())->port[index] = ((port >> 8) & 0xff) | ((port << 8) & 0xff00);
            }
            ctx = DwcMatch_GetWork();
            time = OS_GetTick();
            *(long long *)((char *)ctx + 0x18c) = time;
            DwcMatch_SetState(7);
        }
    } else {
        int result;
        if (self->active == 0) return;
        result = func_0204a960(code);
        if (result != 2 && result != 1) return;
        if (self->kind == 0) {
            if (result == 1 || (result == 2 && self->count >= 1)) {
                void *ctx;
                self->active = 0;
                if (func_02049910(0) == 0) return;
                ctx = DwcMatch_GetWork();
                if (func_0204cb54(((Entries *)ctx)->entries[B(0xd)]) == 0) return;
            } else {
                self->count++;
                if (func_0204a9b0(func_0204ec90(self)) == 0) return;
            }
        } else {
            void *ctx = DwcMatch_GetWork();
            long long time = OS_GetTick();
            *(long long *)((char *)ctx + 0x184) = time;
            if (result == 1 || (result == 2 && B(0x17c) >= 1)) {
                self->active = 0;
                if (B(0x15) == 3 || B(0x15) == 2) {
                    if (func_02049910(1) == 0) return;
                } else {
                    if (func_02049910(0) == 0) return;
                }
                B(0x17c) = 0;
                W(0x180) = 0;
                ctx = DwcMatch_GetWork();
                *(int *)((char *)ctx + 0x184) = 0;
                *(int *)((char *)ctx + 0x188) = 0;
                ctx = DwcMatch_GetWork();
                if (func_0204cc20(((Entries *)ctx)->entries[B(0xd) + 1]) == 0) return;
            }
        }
    }
}
