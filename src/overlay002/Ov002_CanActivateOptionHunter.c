#include "game/ov002_duel.h"
#include "game/card_text.h"

#include "game/ov002_effect.h"
#include "game/ov002_battle.h"

int Ov002_CanActivateOptionHunter(Ov002Effect *self) {
    if (self->event == EVENT_DESTROYED) {
        if (self->departure.controller != self->player) {
            return 0;
        }
        if (self->departure.destination != 0xe) {
            return 0;
        }
        return Card_IsMonster(gOv002_Duel.records[self->departure.copy].id) != 0;
    }
    return 0;
}
