#include "../game/ov002_tables.h"
#include "../game/ov002_field.h"
#include "game/card_ids.h"
#include "../game/ov002_events.h"

int Ov002_StandbyDestinyHeroFearMonger(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_TriggerSavedStandbyEffect(turnPlayer, GRAVE, DESTINY_HERO_FEAR_MONGER);
}
