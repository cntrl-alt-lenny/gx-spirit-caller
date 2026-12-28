#include "../game/ov002_command.h"
#include "../game/ov002_battle.h"
#include "game/ov002_screen.h"
#include "game/card_ids.h"

#define NO_SCREEN 0x4a                  /* no screen has this number: it waits for the board */

extern Ov002CardWord gOv002_MovingCard;
extern int gOv002_DuelInfo[];
extern unsigned int Card_GetLevel(int id);
extern int Card_GetFrame(int id), Card_IsMonster(int id), Card_IsToken(int id),
        Card_IsElementalHero(int id), Card_IsInSet1837_1913_1962_19BF(int card);
extern void Ov002_AddToDuelRecord(int id, int amount);
extern void Ov002_AppendSlotEffect(int player, int slot, int kindAndParameter, int pair, int value);
extern void Ov002_RemoveEffectsById(int index, int effectId, int removeAll);
extern int Ov002_CardHasAttribute(int id, int attribute);
extern void Ov002_CopyCardWord(Ov002CardWord *dst, const Ov002CardWord *src);
extern void Ov002_RemoveCardAt(int player, int kind, int extra);
extern void Ov002_PlaceCardAt(int player, int area, int value, Ov002CardWord *card);
extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern void Ov002_AddToActiveCardCounters(int player, int id, int amount),
        Ov002_SetActiveCardFlag5(int player, int id);
extern int Ov002_GetBattlePositionAt(int player, int area, int index),
        Ov002_IsCardVisible(int player, int area, int index);
extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern int Ov002_IsScreenCommandBusy(int screen);

/* A is the slot, B the area the card goes to, and bit 0 of C says the opponent destroyed it. */
void Ov002_CommandDestroyInBattle(void) {
    int player = COMMAND_PLAYER;
    int slot = COMMAND.a;
    int destination = COMMAND.b;
    int opposing = (COMMAND.c & 1) ? 1 : 0;

    Ov002Slot *saved = player == BATTLE.player && slot == BATTLE.slot ? &BATTLE.savedSlots[0]
                                                                     : &BATTLE.savedSlots[1];
    int cardId = saved->card.id;
    int i;
    Ov002CardLocation from, to;

    switch (COMMAND_QUEUE.step) {
    case 0:
        Ov002_StartScreenCommand(SCREEN_BATTLE_DESTRUCTION, player, slot, COPY(saved->card));
        COMMAND_QUEUE.step++;
        COMMAND_QUEUE.scratch = 0;
        return;
    case 1:
        if (Ov002_IsScreenCommandBusy(SCREEN_BATTLE_DESTRUCTION)) {
            return;
        }
        COMMAND_QUEUE.step++;
        return;
    case 2:
        saved->card.opposingEffect = opposing;
        saved->card.destroyed = 1;
        saved->card.battleDestructionMark = 1;
        saved->card.fromEarlierTurn = 0;
        if (destination == REMOVED) {
            saved->card.used = 0;
        }
        if (destination == GRAVE && Card_IsToken(saved->card.id) == 0) {
            if (slot < MONSTER_SLOTS && destination == GRAVE &&
                    Card_IsMonster(saved->card.id) != 0) {
                if (player == saved->card.player) {
                    SLOT(player, PLAYER_EFFECTS).flags |= 0x2000000;
                }
                if ((int)Card_GetLevel(saved->card.id) >= 8) {
                    Ov002_AppendSlotEffect(player, PLAYER_EFFECTS, 1, 0x165a, 0);
                }
                Ov002_AddToActiveCardCounters(0, FATAL_ABACUS, 1 << (saved->card.player << 3));
                Ov002_AddToActiveCardCounters(1, FATAL_ABACUS, 1 << (saved->card.player << 3));
                if (Ov002_CardHasAttribute(saved->card.id, 4)) {
                    Ov002_SetActiveCardFlag5(player, BACKFIRE);
                }
                if (Card_IsInSet1837_1913_1962_19BF(saved->card.id)) {
                    for (i = FIRST_BACK_ROW; i < FIELD_SLOT; i++) {
                        if (Ov002_IsCardActiveAt(player, i, 0x1972)) {
                            Ov002_AppendSlotEffect(player, i, 1, 0x1972, 0);
                        }
                    }
                }
                if ((saved->flags >> 25) & 1) {
                    Ov002_RemoveEffectsById(SLOT(player, PLAYER_EFFECTS).chain, 0x197d, 0);
                }
            }
            Ov002_AddToActiveCardCounters(0, SKULL_INVITATION, 1 << (saved->card.player << 3));
            Ov002_AddToActiveCardCounters(1, SKULL_INVITATION, 1 << (saved->card.player << 3));
            if (Card_IsMonster(saved->card.id)) {
                Ov002_SetActiveCardFlag5(1 - saved->card.player, COFFIN_SELLER);
            }
        }
        if (destination == REMOVED && Card_IsToken(saved->card.id) == 0) {
            Ov002_AddToActiveCardCounters(0, SOUL_ABSORPTION, 1);
            Ov002_AddToActiveCardCounters(1, SOUL_ABSORPTION, 1);
        }
        if (Card_IsMonster(cardId) && (int)Card_GetLevel(cardId) <= 2 && !Card_GetFrame(cardId)) {
            Ov002_AppendSlotEffect(player, PLAYER_EFFECTS, 1, HUMAN_WAVE_TACTICS, 0);
        }
        if (Card_IsElementalHero(cardId)) {
            Ov002_AppendSlotEffect(player, PLAYER_EFFECTS, 2, HERO_SPIRIT, 0);
        }
        Ov002_CopyCardWord(&gOv002_MovingCard, &saved->card);
        if (player == (gOv002_DuelInfo[1] ^ 1) && opposing) {
            Ov002_AddToDuelRecord(15, 1);
            if (DUEL.turnPlayer == player) {
                Ov002_AddToDuelRecord(16, 1);
            }
            if (destination == REMOVED && !Card_IsToken(cardId)) {
                Ov002_AddToDuelRecord(0x26, 1);
                if (Card_IsMonster(COMMAND_QUEUE.card.id)) {
                    Ov002_AddToDuelRecord(0x27, 1);
                }
            }
            if (destination == DECK && !Card_IsToken(cardId)) {
                Ov002_AddToDuelRecord(0x2c, 1);
                Ov002_AddToDuelRecord(0x2a, 1);
            }
        }
        if (player == BATTLE.player && slot == BATTLE.slot) {
            BATTLE.sides[0].destroy = 0;
        } else if (player == BATTLE.other && slot == BATTLE.otherSlot) {
            BATTLE.sides[1].destroy = 0;
        }
        from.player = (u16)player;
        from.area = (u16)slot;
        from.index = 0xff;
        from.battlePosition = saved->battlePosition;
        from.faceUp = saved->faceUp;
        to.player = (u16)COMMAND_QUEUE.card.player;
        to.area = (u16)destination;
        to.index = (u16)(destination != DECK);
        Ov002_RemoveCardAt(from.player, from.area, from.index);
        Ov002_PlaceCardAt(to.player, to.area, to.index, &gOv002_MovingCard);
        to.battlePosition = (u16)Ov002_GetBattlePositionAt(to.player, to.area, to.index);
        to.faceUp = (u16)Ov002_IsCardVisible(to.player, to.area, to.index);
        Ov002_StartScreenCommand(SCREEN_MOVE_CARD, 0x70000 | (u16)COPY(COMMAND_QUEUE.card),
                *(u16 *)&from, *(u16 *)&to);
        COMMAND_QUEUE.step++;
        return;
    case 3:
        Ov002_StartScreenCommand(NO_SCREEN, player, COPY(COMMAND_QUEUE.card), 0);
        COMMAND_QUEUE.step++;
        return;
    case 4:
        if (!Ov002_IsScreenCommandBusy(NO_SCREEN)) {
            COMMAND_QUEUE.active = 0;
        }
    }
}
