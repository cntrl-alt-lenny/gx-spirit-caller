#include "game/card_ids.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_tables.h"

int Ov002_EndPhaseSummonerOfIllusions(int turnPlayer) {
    if (Ov002_CountActiveCards(ROYAL_COMMAND) != 0) {
        return 1;
    }
    if (Ov002_CountActiveCards(FIEND_SKULL_DRAGON) != 0) {
        return 1;
    }
    return Ov002_DestroyEndPhaseMonsters(turnPlayer, SUMMONER_OF_ILLUSIONS);
}
