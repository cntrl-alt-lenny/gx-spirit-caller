#include "../game/ov002_duel.h"

struct Card {
    u16 id;
    u16 side:1;
    u16 pad1:5;
    u16 kind:6;
    u16 pad2:4;
    char pad3[16];
    u32 idx:9;
    u32 side9:1;
    u32 field10:4;
    u32 pad14:1;
    u32 bit15:1;
    u32 bit16:1;
    u32 pad17:1;
    u32 side18:1;
    u32 nib:4;
};

extern int Card_IsDestinyHero(int a0);
extern int Ov002_CountListableCards(void *self, int arg1, int arg2);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanSpecialSummon(int a);
int Ov002_CanActivateDestinyMirage(struct Card *self) {
    if (self->kind == 0x1b && self->side9 == self->side && self->field10 <= 4 && self->side18 != self->side && !self->bit16 && self->bit15 && self->nib == 0xe && Card_IsDestinyHero(data_ov002_022cf08c.records[self->idx].id)) {
        if (Ov002_CountListableCards((void *)self->side, self->id, 0) == 0) return 0;
        if (Ov002_CountFreeMonsterZones(self->side) == 0) return 0;
        return Ov002_CanSpecialSummon(self->side) != 0;
    }
    return 0;
}
