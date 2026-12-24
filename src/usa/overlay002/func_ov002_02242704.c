#include "../game/ov002_duel.h"

typedef struct { unsigned short f0; unsigned short f2; } Self;
typedef struct { char pad[0x5b8]; int state; } State;
extern State data_ov002_022ce1a8;

extern int Ov002_CountFittingSlots(void *self);
extern void func_ov002_0229ce00(char *dst, const char *fmt, int val);
extern void func_ov002_021ae320(int a, int b);
extern void func_ov002_022592c0(int a, int b, int c);
extern int func_ov002_0223fc8c(void *arg0, int arg1, int arg2);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_AddTarget(Self *self, int a, int b);
int func_ov002_02242704(Self *self) {
    char buf[0x100];
    switch (data_ov002_022ce1a8.state) {
    case 0:
        if (Ov002_CountFittingSlots(self) < 2) return 1;
        func_ov002_0229ce00(buf, (const char *)0xa1, 2);
        func_ov002_021ae320((unsigned)(self->f2 << 31) >> 31, (int)buf);
    case 2:
        func_ov002_022592c0((unsigned)(self->f2 << 31) >> 31, self->f0, (int)func_ov002_0223fc8c);
        data_ov002_022ce1a8.state++;
        return 0;
    case 1:
    case 3:
        if (Ov002_IsTargetPicked() != 0) {
            Ov002_AddTarget(self, data_ov002_022cf08c.selectedPlayer, data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex);
            data_ov002_022ce1a8.state++;
            return 0;
        } else {
            data_ov002_022ce1a8.state--;
            return 0;
        }
    default: return 1;
    }
}
