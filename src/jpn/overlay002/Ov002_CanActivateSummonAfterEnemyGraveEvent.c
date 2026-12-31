#include "../game/ov002_battle.h"
#include "../game/card_text.h"
#include "../game/ov002_activation_summon.h"

int Ov002_CanActivateSummonAfterEnemyGraveEvent(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->event == EVENT_DESTROYED) {
        if ((int)effect->departure.controller != 1 - (int)effect->player) {
            return 0;
        }
        if (effect->departure.destination != GRAVE) {
            return 0;
        }
        if (!Card_IsMonster(DUEL.records[effect->departure.copy].id)) {
            return 0;
        }
        if ((int)(effect->departure.copy & 1) != 1 - (int)effect->player) {
            return 0;
        }
        return Ov002_CanActivateSpecialSummonWithFreeZone(effect, previous);
    }
    return 0;
}
