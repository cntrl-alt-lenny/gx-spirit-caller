#include "../game/ov002_card_word.h"
#include "../game/ov002_command.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_records.h"
#include "../game/ov002_turn.h"
#include "game/card_ids.h"
#include "../game/card_text.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_counters.h"
#include "../game/ov002_effects.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_slot_stats.h"

/* A bit of slots[PLAYER_EFFECTS].flags: a monster of the player went from the field to the grave.
 * Last Will asks for it. */
enum { PLAYER_LOST_MONSTER = 0x2000000 };
enum { RECORD_TRIBUTES = 30 };

/* The high halfword of the first screen argument says how the card moves. 8 has no animation. */
#define MOVE_TRIBUTE (8 << 16)

extern u32 Card_GetLevel(int id);
extern int Card_IsToken(int id);

/* Show the tribute, tell the cards that count such moves, then move the card to its destination. */
void Ov002_CommandTributeCard(void) {
    int player = COMMAND_PLAYER;
    int area = COMMAND.a;
    int destination = COMMAND.b;
    int copy = COMMAND.c;
    int index = (u16)(Ov002_FindCard(copy) >> 16);
    Ov002CardWord *card;
    Ov002CardLocation from, to;

    switch (COMMAND_QUEUE.step) {
    case 0:
        if (Ov002_IsScreenCommandBusy(SCREEN_USE_TRIBUTE) != 0) {
            return;
        }
        COMMAND_QUEUE.step++;
        break;
    case 1:
        Ov002_StartScreenCommand(SCREEN_USE_TRIBUTE, player, area, copy);
        COMMAND_QUEUE.step++;
        COMMAND_QUEUE.scratch = 0;
        break;
    case 2:
        if (Ov002_IsScreenCommandBusy(SCREEN_USE_TRIBUTE) != 0) {
            return;
        }
        COMMAND_QUEUE.step++;
        break;
    case 3:
        card = Ov002_GetCardWord(player, area, index);
        card->fromEarlierTurn = 0;
        card->battleDestructionMark = 0;
        card->destroyed = 0;
        card->opposingEffect = 0;
        if (destination == REMOVED) {
            card->used = 0;
        }
        if (destination == GRAVE && Card_IsToken(card->id) == 0) {
            if (area < MONSTER_SLOTS && destination == GRAVE && Card_IsMonster(card->id) != 0) {
                if (player == card->player) {
                    SLOT(player, PLAYER_EFFECTS).flags |= PLAYER_LOST_MONSTER;
                }
                if ((int)Card_GetLevel(card->id) >= 8) {
                    Ov002_AppendSlotEffect(player, PLAYER_EFFECTS, 1, 0x165a, 0);
                }
                Ov002_AddToActiveCardCounters(0, FATAL_ABACUS, 1 << (card->player << 3));
                Ov002_AddToActiveCardCounters(1, FATAL_ABACUS, 1 << (card->player << 3));
            }
            Ov002_AddToActiveCardCounters(0, SKULL_INVITATION, 1 << (card->player << 3));
            Ov002_AddToActiveCardCounters(1, SKULL_INVITATION, 1 << (card->player << 3));
            if (Card_IsMonster(card->id) != 0) {
                Ov002_MarkActiveRowCardsForTrigger(1 - card->player, COFFIN_SELLER);
            }
        }
        if (destination == REMOVED && Card_IsToken(card->id) == 0) {
            Ov002_AddToActiveCardCounters(0, SOUL_ABSORPTION, 1);
            Ov002_AddToActiveCardCounters(1, SOUL_ABSORPTION, 1);
        }
        if (player == DUEL_INFO.localPlayer) {
            Ov002_AddToDuelRecord(RECORD_TRIBUTES, 1);
        }
        Ov002_CopyCardWord(&gOv002_MovingCard, card);
        from.player = (u16)player;
        from.area = (u16)area;
        from.index = (u16)index;
        from.battlePosition = (u16)Ov002_GetBattlePositionAt(from.player, from.area, from.index);
        from.faceUp = (u16)Ov002_IsCardVisible(from.player, from.area, from.index);
        to.player = (u16)COMMAND_QUEUE.card.player;
        to.area = (u16)destination;
        to.index = (u16)(destination != DECK);
        Ov002_RemoveCardAt(from.player, from.area, from.index);
        Ov002_PlaceCardAt(
                to.player, to.area, destination == REMOVED ? 0 : to.index, &gOv002_MovingCard);
        to.battlePosition = (u16)Ov002_GetBattlePositionAt(to.player, to.area, to.index);
        to.faceUp = (u16)Ov002_IsCardVisible(to.player, to.area, to.index);
        Ov002_StartScreenCommand(SCREEN_MOVE_CARD, MOVE_TRIBUTE | (u16)COPY(COMMAND_QUEUE.card),
                *(u16 *)&from, *(u16 *)&to);
        COMMAND_QUEUE.step++;
        break;
    default:
        COMMAND_QUEUE.active = 0;
        break;
    }
}
