#include "game/ov002_effect.h"

/* Ov002_CanActivateOjamaKing: C-39 — loop i in 0..4; if helper(1-bit0, i) is
 * non-zero return 1; else 0. */
typedef unsigned short u16;
extern int Ov002_IsZoneFreeIncludingBattle(int player, int slot);
int Ov002_CanActivateOjamaKing(Ov002Effect *self) {
    int i;
    for (i = 0; i <= 4; i++) {
        if (Ov002_IsZoneFreeIncludingBattle(1 - self->player, i) != 0) return 1;
    }
    return 0;
}
