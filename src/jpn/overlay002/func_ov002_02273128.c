#include "../game/ov002_selection.h"

struct Phase { u32 phase : 8; u32 rest : 24; };
extern struct Phase data_ov002_022cd238;
extern int data_ov002_022cd664[];
extern struct { char pad[0xd70]; int a, b, c; } data_ov002_022d008c;
extern void func_ov002_021ae320(int a, int b);
extern int func_ov002_021de4e4(int a, int b, int c);
extern void func_ov002_02259204(int arg0);
extern int Ov002_IsTargetPicked(void);
extern int func_ov002_02270bb8(int a, int b, int c);
extern void Ov002_AiPickTarget(int a, int b, int (*cb)(int, int, int));
int func_ov002_02273128(void) {
    switch (data_ov002_022cd220.phase) {
    case 0:
        if (data_ov002_022cd664[data_ov002_022cd220.player] == 1) {
            Ov002_AiPickTarget(data_ov002_022cd220.player, data_ov002_022cd220.card, func_ov002_02270bb8);
        } else {
            func_ov002_021ae320(data_ov002_022cd220.player, 0x7e);
            func_ov002_02259204((int)func_ov002_02270bb8);
        }
        data_ov002_022cd238.phase++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked() == 0) return -1;
        func_ov002_021de4e4(data_ov002_022d008c.a, data_ov002_022d008c.b + data_ov002_022d008c.c, 0);
        data_ov002_022cd238.phase++;
        return 0;
    case 2:
        return 1;
    }
    return 0;
}
