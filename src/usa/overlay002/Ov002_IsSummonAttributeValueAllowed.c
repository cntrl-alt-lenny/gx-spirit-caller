#include "game/ov002_decision_cards.h"
#include "../game/card_data.h"
#include "../game/ov002_counters.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_summon_rules.h"

/* An active Barrier Statue on either side allows only its own attribute, and an active card 0x197d of
 * the other side forbids the attribute held in its counter. */
int Ov002_IsSummonAttributeValueAllowed(int player, int attribute) {
    if (attribute != Card_GetAttribute(BARRIER_STATUE_OF_THE_ABYSS)) {
        if (Ov002_CountActiveCards(BARRIER_STATUE_OF_THE_ABYSS) != 0) {
            return 0;
        }
    }
    if (attribute != Card_GetAttribute(BARRIER_STATUE_OF_THE_TORRENT)) {
        if (Ov002_CountActiveCards(BARRIER_STATUE_OF_THE_TORRENT) != 0) {
            return 0;
        }
    }
    if (attribute != Card_GetAttribute(BARRIER_STATUE_OF_THE_INFERNO)) {
        if (Ov002_CountActiveCards(BARRIER_STATUE_OF_THE_INFERNO) != 0) {
            return 0;
        }
    }
    if (attribute != Card_GetAttribute(BARRIER_STATUE_OF_THE_STORMWINDS)) {
        if (Ov002_CountActiveCards(BARRIER_STATUE_OF_THE_STORMWINDS) != 0) {
            return 0;
        }
    }
    if (attribute != Card_GetAttribute(BARRIER_STATUE_OF_THE_DROUGHT)) {
        if (Ov002_CountActiveCards(BARRIER_STATUE_OF_THE_DROUGHT) != 0) {
            return 0;
        }
    }
    if (attribute != Card_GetAttribute(BARRIER_STATUE_OF_THE_HEAVENS)) {
        if (Ov002_CountActiveCards(BARRIER_STATUE_OF_THE_HEAVENS) != 0) {
            return 0;
        }
    }
    if (Ov002_CountEnabledCardsWithCounter(1 - player, 0x197d, attribute) != 0) {
        return 0;
    }
    return 1;
}
