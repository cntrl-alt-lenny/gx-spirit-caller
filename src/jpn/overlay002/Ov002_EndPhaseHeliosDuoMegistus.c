#include "game/card_ids.h"

extern int Ov002_TriggerEndPhaseGraveEffect(int turnPlayer, int effectId);

int Ov002_EndPhaseHeliosDuoMegistus(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_TriggerEndPhaseGraveEffect(turnPlayer, HELIOS_DUO_MEGISTUS);
}
