#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_event_detail.h"
#include "../game/card_text.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_stats.h"
#include "../game/ov002_summon_rules.h"

extern int Card_IsToon(int id);
extern int Card_IsSpecialSummonOnly(int card);

/* Require exactly one battle destruction sent to the Graveyard in this group. Recheck the copy. */
int Ov002_CanActivateTimeMachine(Ov002Effect *effect) {
    int count = 0;
    u32 i;
    u32 location;
    u8 player, area;
    u16 index;
    Ov002CardWord *card;

    if (effect->event != EVENT_DESTROYED) {
        return 0;
    }
    if (Ov002_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    for (i = 0; i < EFFECTS.eventCount; i++) {
        if (EFFECTS.events[i] == EVENT_DESTROYED &&
                gOv002_Chain_EventDetails[i].departure.battleLoss &&
                gOv002_Chain_EventDetails[i].departure.countsAsDestroyed &&
                gOv002_Chain_EventDetails[i].departure.destination == GRAVE) {
            count++;
        }
    }
    if (count == 1 && effect->departure.battleLoss && effect->departure.countsAsDestroyed &&
            effect->departure.destination == GRAVE) {
        location = Ov002_FindCard(effect->departure.copy);
        player = location;
        area = (u16)location >> 8;
        index = location >> 16;
        if (Ov002_FindFreeMonsterZone(effect->departure.controller) < 0) {
            return 0;
        }
        if (area == GRAVE) {
            card = Ov002_GetCardWord(player, area, index);
            if (Card_IsMonster(card->id) &&
                    Ov002_CanSpecialSummonFromGrave(effect->player, player, index)) {
                if (!Card_IsToon(card->id) ||
                        !Card_IsSpecialSummonOnly(card->id) ||
                        Ov002_HasFaceUpToonWorld(effect->player)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

