#include "ov002_core.h"

extern int Ov002_FindInDeckById(int player, int arg1);
extern int func_ov002_02281994(int player, int id);
extern int Ov002_CountMonsters(int arg0);
extern int Ov002_CountMonstersInHand(unsigned int bit0);

int Ov002_AiUsesKingOfTheSwamp(struct Ov002Self *self) {
    if (Ov002_FindInDeckById(self->b0, 0x12e5) < 0) {
        return 0;
    }
    if (func_ov002_02281994(self->b0, 0x12e5) != 0) {
        return 0;
    }
    {
        int r1 = Ov002_CountMonsters(self->b0);
        int r2 = Ov002_CountMonstersInHand(self->b0);
        return (r1 + r2) >= 3;
    }
}
