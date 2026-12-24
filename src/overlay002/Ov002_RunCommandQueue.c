#include "game/ov002_duel.h"

typedef struct { u32 low:2; u32 special:1; u32 busy:1; u32 rest:28; } Bits;
typedef struct { char pad[0x300]; Bits flags; } Flags;
typedef struct { char pad[0x808]; u32 count; int active; int next; int other; } Work;
typedef struct { char pad[8]; int mode; } Mode;
typedef struct { u32 a,b; } Entry;

extern Flags data_ov002_022cd968;
extern Work data_ov002_022ce950;
extern Entry data_ov002_022ce958[];
extern Mode data_ov002_022cd73c;
extern int Ov002_IsScreenCommandBusy(int arg);
extern void func_ov002_0229cd70(int a, int b, int c);
extern int Ov002_RunReceivedCommand(void);
extern void Ov002_DispatchCommand(void);
extern void func_ov002_021b1570(int a, int b, void *c, int n);
extern void func_ov002_021b085c(int a);
int Ov002_RunCommandQueue(void) {
    u32 i;
    if (Ov002_IsScreenCommandBusy(0)) return 1;
    if (data_ov002_022cf16c.linked && data_ov002_022cd968.flags.special)
        return Ov002_RunReceivedCommand();
    switch (data_ov002_022cf16c.commandState) {
    case 0:
        if (data_ov002_022ce950.count == 0) return 0;
        func_ov002_0229cd70((int)&data_ov002_022ce950, (int)data_ov002_022ce958, 8);
        data_ov002_022ce950.count--;
        for (i = 0; i < data_ov002_022ce950.count; i++)
            func_ov002_0229cd70((int)&data_ov002_022ce958[i], (int)&data_ov002_022ce958[i+1], 8);
        data_ov002_022cd968.flags.busy = 1;
        data_ov002_022ce950.active = 1;
        if (data_ov002_022cf16c.linked) {
            func_ov002_021b1570(7, -1, &data_ov002_022ce950, 8);
            data_ov002_022cd968.flags.busy = 0;
        }
        data_ov002_022ce950.next = 0;
        data_ov002_022ce950.other = 0;
        data_ov002_022cf16c.commandState++;
    case 1:
        Ov002_DispatchCommand();
        if (data_ov002_022ce950.active) return 1;
        data_ov002_022cf16c.commandState++;
    case 2:
        if (!data_ov002_022cd968.flags.busy) return 1;
        data_ov002_022cf16c.commandState = 0;
        if (data_ov002_022ce950.count) return 1;
        if (data_ov002_022cd73c.mode == 3 && data_ov002_022ce950.active == 0) {
            func_ov002_021b085c(0);
            return 1;
        }
        return 0;
    }
    return 0;
}
