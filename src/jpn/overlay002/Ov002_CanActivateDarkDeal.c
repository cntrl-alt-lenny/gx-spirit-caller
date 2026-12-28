#include "../game/ov002_effect.h"
#include "ov002_core.h"

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetIcon(int id);
extern int Ov002_CountHandExceptSource(Ov002Effect *effect, int player);

int Ov002_CanActivateDarkDeal(Ov002Effect *self, Ov002Effect *other) {
    if (other == 0) {
        return 0;
    }
    if (other->slot > 10) {
        return 0;
    }
    if (other->category != 0) {
        return 0;
    }
    if (other->player == self->player) {
        return 0;
    }
    if (Card_GetType(other->id) != 0x16) {
        return 0;
    }
    if (Card_GetIcon(other->id) != 0) {
        return 0;
    }
    return Ov002_CountHandExceptSource(self, self->player) != 0;
}
