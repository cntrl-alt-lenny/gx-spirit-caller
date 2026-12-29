#include "../game/ov002_list.h"
#include "game/ov002_ai_cards.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_field_counts.h"

extern int Card_IsFusion(int id);

int Ov002_AiShouldAvoidListCard(int effectId, int index) {
    switch (effectId) {
    case PREMATURE_BURIAL:
    case CALL_OF_THE_HAUNTED:
    case AUTONOMOUS_ACTION_UNIT:
        switch (LIST_CARDS[index].id) {
        case SPIRIT_REAPER:
            return 1;
        case GEARFRIED_THE_IRON_KNIGHT:
            return effectId != CALL_OF_THE_HAUNTED;
        case 0x1914:
            if (Ov002_CountFaceUpSlotMatches(0, 0x1784) == 0 && Ov002_CountFaceUpSlotMatches(1,
                    0x1784) == 0) {
                return 1;
            }
            return 0;
        case LAVA_GOLEM:
            return 1;
        }
        break;
    case UFO_TURTLE:
        switch (LIST_CARDS[index].id) {
        case 0x1835:
            return 1;
        }
        break;
    case POLYMERIZATION:
    case FUSION_GATE:
    case MIRACLE_FUSION:
    case FUTURE_FUSION:
        if (LIST_CARDS[index].id == ELEMENTAL_HERO_RAMPART_BLASTER ||
                LIST_CARDS[index].id == ELEMENTAL_HERO_MADBALLMAN) {
            return 1;
        }
        break;
    case THE_WARRIOR_RETURNING_ALIVE:
    case MONSTER_REINCARNATION:
    case WROUGHTWEILER:
    case POT_OF_AVARICE:
        return Card_IsFusion(effectId);
    }
    return 0;
}
