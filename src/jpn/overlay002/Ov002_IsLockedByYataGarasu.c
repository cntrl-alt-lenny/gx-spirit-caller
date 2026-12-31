#include "game/card_ids.h"
#include "../game/ov002_duel.h"
#include "game/ov002_areas.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_field.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_effects.h"

int Ov002_IsLockedByYataGarasu(int a) {
    int other;

    if (Ov002_SlotHasEffect(a, PLAYER_EFFECTS, YATA_GARASU) == 0) {
        return 0;
    }
    if ((int)gOv002_Duel.players[a & 1].handCount != 0) {
        return 0;
    }
    if (Ov002_CountMonsters(a) != 0) {
        return 0;
    }
    if (Ov002_CountSpellsAndTraps(a) != 0) {
        return 0;
    }

    other = 1 - a;
    if (Ov002_CountInHand(other, YATA_GARASU) == 0 &&
            Ov002_CountActiveCardsOf(other, YATA_GARASU, -1) == 0) {
        return 0;
    }
    return 1;
}
