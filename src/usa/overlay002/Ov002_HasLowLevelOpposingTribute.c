#include "game/ov002_effect_cards.h"
#include "game/ov002_areas.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_summon_materials.h"

/* Interior label for the flags of the player effect slot. */
extern char gOv002_Duel_PlayerFlags[];

int Ov002_HasLowLevelOpposingTribute(int player) {
    int slot;
    int opponent;
    int offset;
    Ov002Selection *choice;

    if ((gOv002_Duel.players[player & 1].slots[PLAYER_EFFECTS].flags >> 17) & 1) {
        return 0;
    }
    if (Ov002_CountActiveCards(MASK_OF_RESTRICT) > 0) {
        return 0;
    }
    choice = &SUMMON;
    choice->player = player;
    opponent = 1 - player;
    slot = 0;
    offset = slot;
    choice->specialSummon = 1;
    choice->count = 0;
    for (; slot <= LAST_MONSTER_SLOT; slot++) {
        if (Ov002_FilterLowLevelOpposingTribute(opponent, slot, offset) != 0) {
            return 1;
        }
    }
    return 0;
}
