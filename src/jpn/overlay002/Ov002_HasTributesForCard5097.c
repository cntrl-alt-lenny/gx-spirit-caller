#include "game/ov002_effect_cards.h"
#include "game/ov002_display_cards.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_stats.h"
#include "../game/ov002_summon_materials.h"
#include "../game/ov002_summon_rules.h"

int Ov002_HasTributesForCard5097(int player) {
    int side;
    int slot;
    int i;

    if (Ov002_CountTributableMonstersExcept(player, -1) < 2) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        side = player ^ i;
        for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
            if (Ov002_CanTribute(player, side, slot) != 0) {
                switch (Ov002_GetSlotCardId(side, slot)) {
                case GRAND_TIKI_ELDER:
                case MELCHID_THE_FOUR_FACE_BEAST:
                    return 1;
                }
            }
        }
    }
    return 0;
}
