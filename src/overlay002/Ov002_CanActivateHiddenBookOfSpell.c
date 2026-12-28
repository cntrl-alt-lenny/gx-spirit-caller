#include "game/ov002_effect.h"

/* Ov002_CanActivateHiddenBookOfSpell: C-39 — guard a global word == bit0, then return
 * helper(bit0, f0, 0) >= 2. */
typedef unsigned short u16;
extern char data_ov002_022d016c[];
extern int Ov002_CountListableCards(int player, int card, int filter);
int Ov002_CanActivateHiddenBookOfSpell(Ov002Effect *self) {
    if (*(int *)(data_ov002_022d016c + 0xcec) != self->player) return 0;
    return Ov002_CountListableCards(self->player, self->id, 0) >= 2;
}
