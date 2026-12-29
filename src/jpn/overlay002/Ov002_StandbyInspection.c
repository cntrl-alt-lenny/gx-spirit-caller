#include "../game/ov002_tables.h"
#include "game/card_ids.h"
#include "../game/ov002_events.h"

int Ov002_StandbyInspection(int turnPlayer) {
    return Ov002_OfferStandbyEffect(1 - turnPlayer, INSPECTION);
}
