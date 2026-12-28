#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_event_detail.h"

extern int Ov002_CanSpecialSummon(int player);
extern u32 Ov002_FindCard(u32 copy);
extern int Ov002_FindFreeMonsterZone(int player);
extern void *Ov002_GetCardWord(int player, int area, int index);
extern int Card_IsMonster(int id);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);
extern int Card_IsToon(int id);
extern int Card_IsSpecialSummonOnly(int card);
extern int Ov002_HasFaceUpToonWorld(int arg);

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

