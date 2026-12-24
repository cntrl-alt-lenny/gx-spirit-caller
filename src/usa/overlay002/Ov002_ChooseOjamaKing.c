#include "../game/ov002_duel.h"

struct S0223dad0 {
    u16 id;
    u16 side:1;
    u16 rest:15;
    u16 pad;
    u16 lo:8;
    u16 hi:8;
    u16 arr[1];
};
struct Ov002Self;
struct State { char pad[0x5b8]; int state; };
extern struct State data_ov002_022ce1a8;

extern int func_ov002_02243c40(struct Ov002Self *self, int player, int idx);
extern int Ov002_CountSlotsWhere(void *self, int (*fn)());
extern void func_ov002_021ae320(int a, int b);
extern void func_ov002_022592c0(int a, int b, int c);
extern void Ov002_StartSlotSelection(int arg0, int arg1, int arg2);
extern int Ov002_IsTargetPicked(void);
extern void func_ov002_021d8680(int arg0, int arg1);
extern void func_ov002_0223d9e0(struct S0223dad0 *self, unsigned short val);
int Ov002_ChooseOjamaKing(struct S0223dad0 *self) {
    int a, b;
    switch (data_ov002_022ce1a8.state) {
    case 0:
        if (Ov002_CountSlotsWhere(self, func_ov002_02243c40) == 0)
            return -1;
        func_ov002_021ae320(self->side, 0x9b);
        func_ov002_022592c0(self->side, self->id, (int)func_ov002_02243c40);
        data_ov002_022ce1a8.state++;
        return 0;
    case 2:
    case 4:
        Ov002_StartSlotSelection(self->side, self->id, (int)func_ov002_02243c40);
        data_ov002_022ce1a8.state++;
        return 0;
    case 1:
    case 3:
    case 5:
        if (Ov002_IsTargetPicked() != 0) {
            a = data_ov002_022cf08c.selectedPlayer;
            b = data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex;
            func_ov002_021d8680(a, b);
            func_ov002_0223d9e0(self, (u16)((unsigned char)a | ((unsigned char)b << 8)));
            if (Ov002_CountSlotsWhere(self, func_ov002_02243c40) == 0)
                return 1;
            data_ov002_022ce1a8.state++;
            return 0;
        }
        if (self->hi != 0)
            return 1;
        data_ov002_022ce1a8.state--;
        return 0;
    }
    return 1;
}
