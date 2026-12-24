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
extern int Ov002_CountFaceUpMonstersOfTypeExcept(int side, unsigned int attr, int skip);
int Ov002_CanActivateTriage(struct Obj *self, int arg) {
    unsigned int attr;
    if (arg != 0) return 0;
    switch (self->type) { case 0x1f: case 0x20: case 0x21:
        attr = self->side & 1;
        if (data_ov002_022cf08c.players[attr].slots[self->slot].card.id != 0) {
            attr = Card_GetType(data_ov002_022cf08c.records[self->card].id);
            if (Ov002_CountFaceUpMonstersOfTypeExcept(0, attr, self->side == 0 ? self->slot : -1) != 0) return 1;
            if (Ov002_CountFaceUpMonstersOfTypeExcept(1, attr, self->side == 1 ? self->slot : -1) != 0) return 1;
        }
    }
    return 0;
}
