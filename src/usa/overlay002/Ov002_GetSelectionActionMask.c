#include "../game/ov002_turn_view.h"
#include "game/ov002_areas.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_field_selection.h"
#include "../game/ov002_slot_stats.h"
#include "../game/ov002_summon_rules.h"

enum { SELECT_MAIN = 2, SELECT_ATTACKER, SELECT_SUMMON = 6 };

#define HAND_COUNT(p) (gOv002_Duel.players[(p) & 1].handCount)

/* Both slot functions take u16 card IDs. Narrowing here adds two shifts before each call. */
extern int Ov002_GetMonsterActionMask(int card, int player, int slot);
extern int Ov002_GetSpellTrapActionMask(int cardId, int player, int slot);

/* The actions the current selection offers for the card at index in the player's area. */
int Ov002_GetSelectionActionMask(int player, int area, u32 index) {
    int actions;
    if (!TURN.selectionActive) {
        return 0;
    }
    switch (TURN.selectionKind) {
    case 1:
        switch (area) {
        case EXTRA_DECK:
        case DECK:
        case GRAVE:
        case REMOVED:
            actions = Ov002_GetAreaViewMask(player, area);
            actions |= Ov002_GetAreaEffectMask(player, area);
            if (player == DUEL_INFO.localPlayer && area == DECK) {
                actions |= 0x1000;
            }
            return actions;
        }
        break;
    case SELECT_MAIN:
    case SELECT_ATTACKER:
        switch (area) {
        case 0:
        case 1:
        case 2:
        case 3:
        case LAST_MONSTER_SLOT:
            area += index;
            if (!SLOT(player, area).card.id) {
                return 0;
            }
            return Ov002_GetMonsterActionMask(Ov002_GetSlotCardId(player, area), player, area);
        case FIRST_BACK_ROW:
        case 6:
        case 7:
        case 8:
        case 9:
        case FIELD_SLOT:
            area += index;
            if (!SLOT(player, area).card.id) {
                return 0;
            }
            return Ov002_GetSpellTrapActionMask(Ov002_GetSlotCardId(player, area), player, area);
        case HAND:
            if (index >= HAND_COUNT(player)) {
                return 0;
            }
            return Ov002_GetHandActionMask(DUEL.players[player & 1].hand[index].id, player, index);
        case EXTRA_DECK:
        case DECK:
        case GRAVE:
        case REMOVED:
            actions = Ov002_GetAreaViewMask(player, area);
            actions |= Ov002_GetAreaEffectMask(player, area);
            if (player == DUEL_INFO.localPlayer && area == DECK) {
                actions |= 0x400;
            }
            return actions;
        }
        break;
    case SELECT_EVENT_REPLY:
        return Ov002_GetEventActionMask(player, area, index);
    case SELECT_CHAIN_REPLY:
        return Ov002_GetChainReplyActionMask(&LINKS[EFFECTS.current - 1], player, area, index);
    case SELECT_SUMMON:
        if (player == DUEL_INFO.localPlayer && area == HAND) {
            Ov002CardWord *entry;
            if (index >= HAND_COUNT(player)) {
                return 0;
            }
            entry = &DUEL.players[player & 1].hand[index];
            return Ov002_GetNormalSummonOrSetMaskByMode(player, COPY_AT(entry), 1, SUMMON.option);
        }
        break;
    /* Kinds 7 and 9: the filter takes (player, area, index). */
    case 7:
    case 9:
        if (TURN.filter) {
            if (area == HAND && index >= HAND_COUNT(player)) {
                return 0;
            }
            return TURN.filter(player, area, index);
        }
        break;
    /* Kinds 8 and 10: the filter takes (effect, player, slot), for places on the field. */
    case 8:
    case 10:
        if (TURN.slotTest && (int)(area + index) <= FIELD_SLOT) {
            if (TURN.slotTest(EFFECTS.effect, player, area + index)) {
                return PICK_TARGET_MASK;
            }
            TURN.actionBlockReason = 9;
        }
        break;
    }
    return 0;
}
