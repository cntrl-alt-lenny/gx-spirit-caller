#include "../game/ov002_duel_info.h"
#include "../game/ov002_command.h"
#include "game/card_ids.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_effects.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_records.h"
#include "../game/ov002_screen.h"
#include "../game/ov002_slot_stats.h"

extern Ov002CardWord gOv002_MovingCard;
extern char gOv002_Duel_PlayerFlags[];

extern unsigned int Card_GetType(int id);
#include "../game/ov002_screen_command.h"
static inline u16 pair(int lo, int hi) {
    return (unsigned char)lo | ((unsigned char)hi << 8);
}
static inline int word(u16 hi, u16 lo) {
    return lo | (hi << 16);
}

void Ov002_CommandPlaceSpellOrTrap(void) {
    int player, cardId, slot, copy, faceUp, handIndex;
    Ov002CardLocation input, from, to;
    int i, j;

    player = COMMAND_PLAYER;
    input = COMMAND.handPlacement;
    copy = COMMAND.c;
    cardId = COMMAND.a;
    slot = input.area;
    faceUp = input.faceUp;
    handIndex = Ov002_FindInHand(player, copy);
    switch (COMMAND_QUEUE.step) {
    case 0:
        Ov002_StartScreenCommand(0x44, player, cardId, faceUp);
        COMMAND_QUEUE.step++;
        break;
    case 1:
        if (Ov002_IsScreenCommandBusy(0x44)) {
            return;
        }
        Ov002_CopyCardWord(&gOv002_MovingCard, &DUEL.players[player & 1].hand[handIndex]);
        from.player = (u16)player;
        from.area = HAND;
        from.index = (u16)handIndex;
        from.battlePosition = 0;
        from.faceUp = (u16)faceUp;
        to.player = (u16)player;
        to.area = (u16)slot;
        to.index = 0;
        to.battlePosition = 0;
        to.faceUp = (u16)faceUp;
        Ov002_RemoveCardAt(from.player, from.area, from.index);
        Ov002_InitSpellOrTrapSlot(player, slot, &gOv002_MovingCard, faceUp);
        if (faceUp) {
            Ov002_WriteSlotFlag(player, slot, 1, 1);
        }
        Ov002_StartScreenCommand(
                0x18, word((u16)(faceUp ? 3 : 4), (u16)copy), *(u16 *)&from, *(u16 *)&to);
        COMMAND_QUEUE.step++;
        break;
    case 2:
        if (!faceUp) {
            if (DUEL.phase == MAIN_PHASE_1) {
                gOv002_Duel.players[DUEL.turnPlayer & 1].slots[PLAYER_EFFECTS].flags |=
                        0x100000;
            }
            if (Card_GetType(cardId) == 0x16) {
                for (i = 0; i < 2; i++) {
                    for (j = 5; j < 10; j++) {
                        if (Ov002_IsCardActiveAt(i, j, ANTI_SPELL_FRAGRANCE)) {
                            Ov002_AppendSlotEffect(player, slot, 8, pair(i, j), 0);
                        }
                    }
                }
            }
            Ov002_StartScreenCommand(0x1c, player, slot, 0);
            if (player == gOv002_DuelInfo.localPlayer) {
                Ov002_AddToDuelRecord(0x1d, 1);
            }
        } else {
            if (Card_GetType(cardId) == 0x17) {
                Ov002_AppendSlotEffect(player, PLAYER_EFFECTS, 1, BUBBLE_ILLUSION, 1);
            }
            Ov002_StartScreenCommand(0x43, player, cardId, 2);
        }
        COMMAND_QUEUE.step++;
        break;
    case 3:
        if (Ov002_IsScreenCommandBusy(0x1c)) {
            return;
        }
        if (Ov002_IsScreenCommandBusy(0x43)) {
            return;
        }
        COMMAND_QUEUE.active = 0;
        return;
    }
}
