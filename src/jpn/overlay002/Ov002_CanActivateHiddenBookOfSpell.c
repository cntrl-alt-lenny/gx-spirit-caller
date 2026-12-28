#include "../game/ov002_effect.h"

typedef unsigned short u16;
extern char data_ov002_022d008c[];
extern int Ov002_CountListableCards(int player, int card, int filter);
int Ov002_CanActivateHiddenBookOfSpell(Ov002Effect *self) {
    if (*(int *)(data_ov002_022d008c + 0xcec) != self->player) return 0;
    return Ov002_CountListableCards(self->player, self->id, 0) >= 2;
}
