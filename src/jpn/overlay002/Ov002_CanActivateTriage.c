#include "../game/ov002_duel.h"

struct Obj {
    unsigned short f0;
    unsigned short pad2:6;
    unsigned short type:6;
    unsigned short rest2:4;
    char pad4[16];
    unsigned int card:9;
    unsigned int side:1;
    unsigned int slot:4;
    unsigned int rest14:18;
};

extern unsigned int Card_GetType(int id);
extern int Ov002_CountFaceUpMonstersOfTypeExcept(int player, int type, int exceptSlot);
struct Ov002Effect;
int Ov002_CanActivateTriage(struct Obj *self, struct Ov002Effect *arg) {
    unsigned int attr;
    if (arg != 0) return 0;
    switch (self->type) { case 0x1f: case 0x20: case 0x21:
        attr = self->side & 1;
        if (gOv002_Duel.players[attr].slots[self->slot].card.id != 0) {
            attr = Card_GetType(gOv002_Duel.records[self->card].id);
            if (Ov002_CountFaceUpMonstersOfTypeExcept(0, attr, self->side == 0 ? self->slot : -1) != 0) return 1;
            if (Ov002_CountFaceUpMonstersOfTypeExcept(1, attr, self->side == 1 ? self->slot : -1) != 0) return 1;
        }
    }
    return 0;
}
