#include "game/ov002_card_word.h"
#include "game/ov002_duel.h"
#include "game/ov002_effect.h"
#include "game/ov002_turn.h"
#include "ov002_core.h"
#include "game/ov002_choose_targets.h"

int Ov002_ChooseEquipTargetIfSourcePresent(Ov002Effect *self, Ov002Effect *a) {
    Ov002CardWord *s;

    if (self->event == EVENT_STANDBY) {
        return 1;
    }
    s = (Ov002CardWord *)((char *)&gOv002_Duel + (self->player & 1) * 0x868 +
            0x30 + self->slot * 20);
    if (self->copy != s->index * 2 + s->player) {
        return 1;
    }
    return Ov002_ChooseEquipTarget(self, a);
}
