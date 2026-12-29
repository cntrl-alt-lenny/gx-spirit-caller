#include "../game/ov002_card_tables.h"
#include "../game/ov002_ai.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_turn.h"
#include "game/ov002_decision_cards.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_field_selection.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_prediction.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_summon_rules.h"

enum { AI_CARD_RULE_COUNT = 276 };
/* The list of every card in an area that has an action available. */
enum { LIST_AREA_ACTIONS = 0xfffe };
/* Actions of a Monster slot, as recorded. */
enum { SLOT_ACTION_FLIP_SUMMON = 5, SLOT_ACTION_TO_ATTACK = 8, SLOT_ACTION_TO_DEFENCE = 9 };

/* How many of the opponent's slots the card's effect could target from this slot. */
static inline int CountTargets(int player, int slot, int id, Ov002CardWord *entry, int opponent) {
    Ov002Effect effect = { 0 };

    effect.id = id;
    effect.player = player;
    effect.slot = slot;
    effect.copy = COPY_AT(entry);
    effect.category = 1;
    return Ov002_CountFittingSlotsOf(&effect, opponent);
}

/* Tries one thing for the computer: a card rule, an action of a card in the Deck or the Grave, or
 * flipping or turning a monster to use its effect. Returns 1 if it did one. */
int Ov002_AiTryEffectsAndFlips(int player) {
    unsigned i;
    const Ov002AiRule *rule = (const Ov002AiRule *)gOv002_AiCardRules;

    for (i = 0; i < AI_CARD_RULE_COUNT; i++, rule++) {
        if (Ov002_AiTryActivateCard(player, rule)) {
            return 1;
        }
    }
    if (Ov002_ListCards(player, LIST_AREA_ACTIONS, DECK)) {
        while (Ov002_GetCardListCount() > 0) {
            int id = Ov002_GetVisibleListCardId(0);
            int index = Ov002_FindInDeckByName(player, id);
            Ov002_RunAreaAction(player, DECK, id, index < 0 ? 0 : COPY(DUEL.players[player &
                    1].deck[index]));
            return 1;
        }
    }
    if (Ov002_ListCards(player, LIST_AREA_ACTIONS, GRAVE)) {
        while (Ov002_GetCardListCount() > 0) {
            int id = Ov002_GetVisibleListCardId(0);
            int index = Ov002_FindLastInGraveByName(player, id);
            Ov002_RunAreaAction(player, GRAVE, id, index < 0 ? 0 : COPY(DUEL.players[player &
                    1].grave[index]));
            return 1;
        }
    }
    if (Ov002_CountActiveCards(SKILL_DRAIN)) {
        return 0;
    }
    {
        int id;
        int playerOffset = (player & 1) * (int)sizeof(Ov002Player);
        char *row = (char *)&DUEL + playerOffset;
        Ov002CardWord *entry = (Ov002CardWord *)(row + 0x30);
        int opponent = 1 - player;
        int slot;
        for (slot = 0; slot <= LAST_MONSTER_SLOT;
                entry = (Ov002CardWord *)((char *)entry + (int)sizeof(Ov002Slot)),
                row += (int)sizeof(Ov002Slot), slot++) {
            id = entry->id;
            if (!Ov002_CanChangeBattlePosition(player, slot)) {
                continue;
            }
            if (Ov002_CanFlipSummon(player, slot)) {
                int useEffect = 0;
                switch (id) {
                case NEEDLE_WORM:
                case PARASITE_PARACIDE:
                case 0x1533:
                case STEALTH_BIRD:
                case 0x19f1:
                    useEffect = 1;
                    break;
                case REAPER_OF_THE_CARDS:
                case TRAP_MASTER:
                case MAN_EATER_BUG:
                case HANE_HANE:
                case PENGUIN_SOLDIER:
                case 0x1227:
                case JOWLS_OF_DARK_DEMISE:
                case ELECTROMAGNETIC_BAGWORM:
                case 0x1413:
                case 0x14cd:
                case 0x14ce:
                case SWARM_OF_SCARABS:
                case SWARM_OF_LOCUSTS:
                case GUARDIAN_SPHINX:
                case 0x16ba:
                case NIGHT_ASSAILANT:
                case 0x17e0:
                case 0x186e:
                case 0x1877:
                case 0x18b5:
                case 0x18ba:
                case 0x18bb:
                case 0x18bf:
                case 0x18c0:
                case 0x18c1:
                case 0x18c2:
                    useEffect = CountTargets(player, slot, id, entry, opponent) > 0;
                    break;
                case CYBER_JAR:
                case MORPHING_JAR_2:
                    useEffect = Ov002_AiCompareBoards(player) < 0;
                    break;
                case MORPHING_JAR:
                    /* handCount; spelt out because the indexed form does not match. */
                    useEffect = *(unsigned *)((char *)&DUEL + PLAYER_OFFSET(player) +
                            12) < 5;
                    break;
                case GREENKAPPA:
                case 0x1489:
                    useEffect = Ov002_CountSpellsAndTraps(opponent) > 1;
                    break;
                }
                if (useEffect) {
                    TURN.selectionPlayer = player;
                    TURN.actionRunning = 1;
                    Ov002_RecordSelectedAction(player, slot, 0, SLOT_ACTION_FLIP_SUMMON);
                    return 1;
                }
            } else if (((Ov002Slot *)(row + 0x30))->battlePosition) {
                int useEffect = 0;
                switch (id) {
                case CRASS_CLOWN:
                    useEffect = CountTargets(player, slot, id, entry, opponent) > 0;
                    break;
                }
                if (useEffect) {
                    TURN.selectionPlayer = player;
                    TURN.actionRunning = 1;
                    Ov002_RecordSelectedAction(player, slot, 0, SLOT_ACTION_TO_ATTACK);
                    return 1;
                }
            } else {
                int useEffect = 0;
                switch (id) {
                case DREAM_CLOWN:
                case 0x1868:
                    useEffect = CountTargets(player, slot, id, entry, opponent) > 0;
                    break;
                }
                if (useEffect) {
                    TURN.selectionPlayer = player;
                    TURN.actionRunning = 1;
                    Ov002_RecordSelectedAction(player, slot, 0, SLOT_ACTION_TO_DEFENCE);
                    return 1;
                }
            }
        }
    }
    return 0;
}
