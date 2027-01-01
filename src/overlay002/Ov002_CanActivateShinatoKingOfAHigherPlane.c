#include "game/ov002_effect.h"
#include "game/ov002_battle.h"
#include "game/ov002_duel.h"
#include "game/card_text.h"

int Ov002_CanActivateShinatoKingOfAHigherPlane(Ov002Effect *self) {
    if (self->event == EVENT_DESTROYED) {
        if (self->eventPlayer == self->player) {
            return 0;
        }
        if (!self->valueBit14) {
            return 0;
        }
        if (self->valueBits19_22 != 0xe) {
            return 0;
        }
        return Card_IsMonster(gOv002_Duel.records[self->eventCopy].id) != 0;
    }
    return 0;
}
