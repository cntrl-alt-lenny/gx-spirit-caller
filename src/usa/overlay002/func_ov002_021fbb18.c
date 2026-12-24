#include "../game/ov002_duel.h"

typedef struct {
    unsigned short f0;
    unsigned short bit0:1;
    unsigned short rest:15;
    char pad4[4];
    unsigned short masks[2];
    unsigned short total;
} Self;
typedef struct { char pad[0x5b4]; int state; } State;
extern State data_ov002_022ce1a8;

extern void func_ov002_021ae320(int a, int b);
extern int Ov002_GetSlotLevel(int player, int slot);
extern void Ov002_SendSlotsWithoutSourceId(unsigned short *p, int arg1);
extern int func_ov002_021e7494(void *arg0, int arg1, int arg2);
extern int Ov002_CountSlotsWhere(void *self, int (*fn)());
extern void Ov002_StartSlotSelection(int arg0, int arg1, int arg2);
extern int Ov002_IsTargetPicked(void);
int func_ov002_021fbb18(Self *p) {
    int slot, bit;
    switch(data_ov002_022ce1a8.state) {
    case 0:
        p->masks[1] = 0;
        p->masks[0] = 0;
        p->total = 0;
        func_ov002_021ae320(p->bit0, 0x3a);
        data_ov002_022ce1a8.state++;
    case 1:
        Ov002_StartSlotSelection(p->bit0, p->f0, (int)func_ov002_021e7494);
        data_ov002_022ce1a8.state++;
        return 0;
    case 2:
        if(Ov002_IsTargetPicked()) {
            slot = data_ov002_022cf08c.selectedPlayer;
            bit = data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex;
            p->total += Ov002_GetSlotLevel(slot, bit);
            p->masks[slot] |= 1 << bit;
            if(Ov002_CountSlotsWhere(p, func_ov002_021e7494) == 0) {
                data_ov002_022ce1a8.state++;
                return 0;
            } else {
                data_ov002_022ce1a8.state--;
                return 0;
            }
        } else {
            if(p->total == 0) { data_ov002_022ce1a8.state = 0; return 0; }
            data_ov002_022ce1a8.state++;
            return 0;
        }
    case 3:
        Ov002_SendSlotsWithoutSourceId((unsigned short *)p, p->masks[0] | (p->masks[1] << 16));
        data_ov002_022ce1a8.state++;
        return 0;
    }
    return 1;
}
