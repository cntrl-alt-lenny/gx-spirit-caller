#include "game/ov002_duel.h"

typedef struct {
    unsigned short id;
    unsigned short side : 1;
    unsigned short rest : 15;
    unsigned short unk4, unk6;
    unsigned short bits, count;
    unsigned short masks[2];
} Entry;
extern struct { char pad[0x5b4]; int state; } data_ov002_022ce288;

extern void func_ov002_021ae400(int a, int b);
extern void Ov002_StartSlotSelection(int arg0, int arg1, int arg2);
extern int Ov002_IsTargetPicked(void);
extern unsigned int Ov002_GetSlotAttributeMask(unsigned int a, unsigned int b);
extern unsigned int func_ov002_021b4618(unsigned int x);
extern int Ov002_TributeOwnSlots(int arg0, int arg1);
extern int func_ov002_021fa0ec(void *a, int b, int c);
extern int func_ov002_0229ade0(int a, int b, int c, int d);
int Ov002_StartElementalBurst(Entry *p) {
    int side, index;
    unsigned int bits;
    Ov002Slot *slot;
    switch (data_ov002_022ce288.state) {
    case 0:
        p->bits = 0;
        p->count = 0;
        p->masks[1] = 0;
        p->masks[0] = 0;
        func_ov002_021ae400(p->side, 0x12);
        data_ov002_022ce288.state++;
        return 0;
    case 1:
        Ov002_StartSlotSelection(p->side, p->id, (int)func_ov002_021fa0ec);
        data_ov002_022ce288.state++;
        return 0;
    case 2:
        if (Ov002_IsTargetPicked()) {
            side = data_ov002_022cf16c.selectedPlayer;
            index = data_ov002_022cf16c.selectedArea + data_ov002_022cf16c.selectedIndex;
            bits = Ov002_GetSlotAttributeMask(side, index);
            (&p->bits)[side + 2] |= 1 << index;
            slot = data_ov002_022cf16c.players[side & 1].slots;
            func_ov002_0229ade0(0x28, side, index, slot[index].card.index * 2 + slot[index].card.player);
            if ((int)func_ov002_021b4618(bits) > 1) p->count++;
            else p->bits |= bits;
            if ((int)(p->count + func_ov002_021b4618(p->bits)) >= 4) {
                Ov002_TributeOwnSlots(p->side, p->masks[0] | (p->masks[1] << 16));
                return 1;
            }
            data_ov002_022ce288.state--;
            return 0;
        }
        func_ov002_0229ade0(0x29, 0, 0, 0);
        data_ov002_022ce288.state = 0;
        return 0;
    default:
        return 0;
    }
}
