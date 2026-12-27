#include "game/card_ids.h"

extern int Ov002_TriggerEndPhaseGraveEffect(int turnPlayer, int effectId);

int Ov002_EndPhaseHeliosTrisMegistus(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_TriggerEndPhaseGraveEffect(turnPlayer, HELIOS_TRIS_MEGISTUS);
}
