#include "../game/ov002_effect.h"

struct RowFields {
    unsigned int id:13;
    unsigned int bit13:1;
    unsigned int pad:8;
    unsigned int fieldA:8;
    unsigned int pad2:2;
};
extern char gOv002_Duel[];
extern char gOv002_Duel_SlotActive[];
extern int Ov002_ResolveDestroyTarget(Ov002Effect *effect, Ov002Effect *unusedPrevious);
int Ov002_ResolveDestroyTargetIfActive(Ov002Effect *self, Ov002Effect *arg) {
    char *rowBase = gOv002_Duel + (self->player & 1) * 0x868 + 0x30;
    struct RowFields *row = (struct RowFields *)(rowBase + self->slot * 20);
    if (self->copy != row->fieldA * 2 + row->bit13)
        return 0;
    if (*(unsigned short *)(gOv002_Duel_SlotActive + (self->player & 1) * 0x868 + self->slot * 20) == 0)
        return 0;
    return Ov002_ResolveDestroyTarget(self, arg);
}


