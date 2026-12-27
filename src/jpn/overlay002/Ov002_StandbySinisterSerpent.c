#include "game/card_ids.h"

extern int Ov002_TriggerUnusedStandbyGraveCard(unsigned int player, int cardId);

int Ov002_StandbySinisterSerpent(int turnPlayer, int unused1, int unused2, int unused3) {
    return Ov002_TriggerUnusedStandbyGraveCard(turnPlayer, SINISTER_SERPENT);
}
