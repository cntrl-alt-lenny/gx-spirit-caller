#include "../game/ov002_duel.h"

typedef struct {
    unsigned short id;
    unsigned short bit : 1;
    unsigned short pad : 5;
    unsigned short tag : 6;
    unsigned short top : 4;
    unsigned short rest[3];
    unsigned short result;
} Self;
typedef struct { char pad[0x5b4]; int state; } Global;
extern Global data_ov002_022ce1a8;

extern void func_ov002_021ae320(int a, int b);
extern int Ov002_SendSlotWithoutSourceId(void *arg0, int arg1, int arg2);
extern int Ov002_EffectFitsSlot(int a0, int a1, int a2);
extern void Ov002_StartSlotSelection(int arg0, int arg1, int arg2);
extern int Ov002_IsTargetPicked(void);
int func_ov002_021f62f0(Self *p) {
    if (p->tag == 0x23) return 1;
    switch (data_ov002_022ce1a8.state) {
    case 0:
        func_ov002_021ae320(p->bit, 0x3a);
        Ov002_StartSlotSelection(p->bit, p->id, (int)Ov002_EffectFitsSlot);
        data_ov002_022ce1a8.state++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked()) {
            int slot = data_ov002_022cf08c.selectedPlayer;
            int index = data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex;
            p->result = data_ov002_022cf08c.players[slot & 1].slots[index].card.id;
            Ov002_SendSlotWithoutSourceId(p, slot, index);
            return 1;
        }
        data_ov002_022ce1a8.state--;
        return 0;
    default:
        return 1;
    }
}
