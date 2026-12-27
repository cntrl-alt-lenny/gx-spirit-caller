#include "../game/ov002_command.h"
#include "../game/ov002_battle.h"
#include "game/card_ids.h"

extern Ov002Slot gOv002_SavedBattleSlots[], gOv002_SavedTargetSlot;
extern Ov002CardWord data_ov002_022cf088;
extern char data_ov002_022cf1a8[], data_ov002_022cf1a2[];
extern int data_ov002_022cd65c[];
extern unsigned int Card_GetLevel(int id);
extern int Card_GetFrame(int id), Card_IsMonster(int id), Card_IsToken(int id),
        Card_IsElementalHero(int id), func_0202efa8(int card);
extern void Ov002_AddToDuelRecord(int id, int amount);
extern void Ov002_AppendSlotEffect(int player, int slot, int kindAndParameter, int pair, int value);
extern void Ov002_RemoveEffectsById(int index, int effectId, int removeAll);
extern int Ov002_CardHasAttribute(int a, int b);
extern void Ov002_CopyCardWord(int *dst, const int *src);
extern void Ov002_RemoveCardAt(int player, int kind, int extra);
extern void Ov002_PlaceCardAt(int player, int kind, int options, Ov002CardWord *card);
extern int Ov002_IsCardActiveAt(int player, int slot, int id);
extern void Ov002_AddToActiveCardCounters(int player, int arg1, int arg2),
        Ov002_SetActiveCardFlag5(int player, int arg);
extern int Ov002_GetBattlePositionAt(int player, int area, int index),
        func_ov002_021c97ac(int player, int area, int index);
extern int Ov002_StartScreenCommand(int command, int args, int b, int c);

void Ov002_CommandDestroyInBattle(void) {
    int player = COMMAND_PLAYER;
    int slot = COMMAND.a;
    int destination = COMMAND.b;
    int opposing = (COMMAND.c & 1) ? 1 : 0;

    Ov002CardWord *card = player == BATTLE.player && slot == BATTLE.slot
                                  ? &gOv002_SavedBattleSlots[0].card
                                  : &gOv002_SavedTargetSlot.card;
    int cardId = card->id;
    int i;
    Ov002CardLocation from, to;
    switch (COMMAND_QUEUE.step) {
    case 0:
        Ov002_StartScreenCommand(0x1e, player, slot, COPY_AT(card));
        COMMAND_QUEUE.step++;
        COMMAND_QUEUE.scratch = 0;
        return;
    case 1:
        if (Ov002_IsScreenCommandBusy(0x1e)) {
            return;
        }
        COMMAND_QUEUE.step++;
        return;
    case 2:
        card->opposingEffect = opposing;
        card->destroyed = 1;
        card->battleDestructionMark = 1;
        card->fromEarlierTurn = 0;
        if (destination == REMOVED) {
            card->used = 0;
        }
        if (destination == GRAVE && Card_IsToken(card->id) == 0) {
            if (slot < 5 && destination == GRAVE && Card_IsMonster(card->id) != 0) {
                if (player == card->player) {
                    *(unsigned int *)(data_ov002_022cf1a8 +
                                      (player & 1) * (int)sizeof(Ov002Player)) |= 0x2000000;
                }
                if ((int)Card_GetLevel(card->id) >= 8) {
                    Ov002_AppendSlotEffect(player, PLAYER_EFFECTS, 1, 0x165a, 0);
                }
                Ov002_AddToActiveCardCounters(0, FATAL_ABACUS, 1 << (card->player << 3));
                Ov002_AddToActiveCardCounters(1, FATAL_ABACUS, 1 << (card->player << 3));
                if (Ov002_CardHasAttribute(card->id, 4)) {
                    Ov002_SetActiveCardFlag5(player, BACKFIRE);
                }
                if (func_0202efa8(card->id)) {
                    for (i = 5; i < 10; i++) {
                        if (Ov002_IsCardActiveAt(player, i, 0x1972)) {
                            Ov002_AppendSlotEffect(player, i, 1, 0x1972, 0);
                        }
                    }
                }
                if ((*(unsigned int *)((char *)card + 0x10) >> 25) & 1) {
                    Ov002_RemoveEffectsById(
                            *(u16 *)(data_ov002_022cf1a2 + (player & 1) * (int)sizeof(Ov002Player)),
                            0x197d, 0);
                }
            }
            Ov002_AddToActiveCardCounters(0, SKULL_INVITATION, 1 << (card->player << 3));
            Ov002_AddToActiveCardCounters(1, SKULL_INVITATION, 1 << (card->player << 3));
            if (Card_IsMonster(card->id)) {
                Ov002_SetActiveCardFlag5(1 - card->player, COFFIN_SELLER);
            }
        }
        if (destination == REMOVED && Card_IsToken(card->id) == 0) {
            Ov002_AddToActiveCardCounters(0, SOUL_ABSORPTION, 1);
            Ov002_AddToActiveCardCounters(1, SOUL_ABSORPTION, 1);
        }
        if (Card_IsMonster(cardId) && (int)Card_GetLevel(cardId) <= 2 && !Card_GetFrame(cardId)) {
            Ov002_AppendSlotEffect(player, PLAYER_EFFECTS, 1, HUMAN_WAVE_TACTICS, 0);
        }
        if (Card_IsElementalHero(cardId)) {
            Ov002_AppendSlotEffect(player, PLAYER_EFFECTS, 2, HERO_SPIRIT, 0);
        }
        Ov002_CopyCardWord((int *)&data_ov002_022cf088, (const int *)card);
        if (player == (data_ov002_022cd65c[1] ^ 1) && opposing) {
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
        from.battlePosition = *(u16 *)((char *)card + 6);
        from.faceUp = *(u16 *)((char *)card + 8);
        to.player = (u16)COMMAND_QUEUE.card.player;
        to.area = (u16)destination;
        to.index = (u16)(destination != DECK);
        Ov002_RemoveCardAt(from.player, from.area, from.index);
        Ov002_PlaceCardAt(to.player, to.area, to.index, &data_ov002_022cf088);
        to.battlePosition = (u16)Ov002_GetBattlePositionAt(to.player, to.area, to.index);
        to.faceUp = (u16)func_ov002_021c97ac(to.player, to.area, to.index);
        Ov002_StartScreenCommand(
                0x18, 0x70000 | (u16)COPY(COMMAND_QUEUE.card), *(u16 *)&from, *(u16 *)&to);
        COMMAND_QUEUE.step++;
        return;
    case 3:
        Ov002_StartScreenCommand(0x4a, player, COPY(COMMAND_QUEUE.card), 0);
        COMMAND_QUEUE.step++;
        return;
    case 4:
        if (!Ov002_IsScreenCommandBusy(0x4a)) {
            COMMAND_QUEUE.active = 0;
        }
    }
}
