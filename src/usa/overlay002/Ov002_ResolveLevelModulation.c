#include "../game/ov002_duel.h"

typedef struct {
    u16 field0;
    u16 player : 1;
    u16 unused1 : 13;
    u16 flip : 1;
    u16 unused2 : 1;
    u16 field4;
    u16 low : 8;
    u16 high : 8;
} Self;
struct Node0223def4 { char _pad[8]; u16 arr8[5]; u16 f18; };

extern int Ov002_FindInGrave(int player, int id);
extern int func_ov002_021b9ac0(Ov002CardWord *p);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_DrawCards(int a, int b);
extern int Ov002_GetTargetCopy(struct Node0223def4 *self, int idx);
extern void func_ov002_0227acc8(int side, void *p, int c, int d);
int Ov002_ResolveLevelModulation(Self *self) {
    int side = self->player ^ self->flip;
    int index;
    Ov002CardWord *entry;
    Ov002_DrawCards(1 - self->player, 2);
    if (!Ov002_CountFreeMonsterZones(side)) return 0;
    if (!Ov002_CanSpecialSummon(side)) return 0;
    if (self->high == 1) {
        index = Ov002_FindInGrave(side, Ov002_GetTargetCopy((struct Node0223def4 *)self, 0));
        if (index >= 0) {
            entry = &data_ov002_022cf08c.players[side & 1].grave[index];
            if (!func_ov002_021b9ac0(entry)) return 0;
            func_ov002_0227acc8(side, entry, 1, self->field0 << 16);
        }
    }
    return 0;
}
