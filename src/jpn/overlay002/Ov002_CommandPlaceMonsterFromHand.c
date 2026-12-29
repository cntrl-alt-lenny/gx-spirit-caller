#include "../game/ov002_duel_info.h"
#include "../game/ov002_command.h"
#include "game/card_ids.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_effects.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_records.h"
#include "../game/ov002_screen.h"
#include "../game/ov002_slot_effects.h"
#include "../game/ov002_slot_stats.h"

extern Ov002CardWord gOv002_MovingCard;

#include "../game/ov002_screen_command.h"
static inline int word(u16 hi, u16 lo) {
    return lo | (hi << 16);
}

/* The low bit of C sets player flag 17. The remaining bits identify the hand copy. */
void Ov002_CommandPlaceMonsterFromHand(void) {
    int player, cardId, copy, slot, faceUp, handIndex, battlePosition, setPlayerFlag;
    Ov002CardLocation input, from, to;

    player = COMMAND_PLAYER;
    input = COMMAND.handPlacement;
    copy = COMMAND.c >> 1;
    setPlayerFlag = COMMAND.c & 1;
    cardId = COMMAND.a;
    slot = input.area;
    faceUp = input.faceUp;
    battlePosition = input.battlePosition;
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
        to.battlePosition = (u16)battlePosition;
        to.faceUp = (u16)faceUp;
        Ov002_RemoveCardAt(from.player, from.area, from.index);
        Ov002_InitMonsterSlot(player, slot, &gOv002_MovingCard, battlePosition, faceUp);
        if (faceUp) {
            Ov002_WriteSlotFlag(player, slot, 2, 1);
        }
        Ov002_StartScreenCommand(
                0x18, word((u16)(faceUp ? 1 : 4), (u16)copy), *(u16 *)&from, *(u16 *)&to);
        COMMAND_QUEUE.step++;
        break;
    case 2:
        if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, COST_DOWN)) {
            int value = Ov002_CountSlotEffects(player, PLAYER_EFFECTS, COST_DOWN);
            Ov002_AppendSlotEffect(player, slot, 1, COST_DOWN, value);
        }
        if (setPlayerFlag) {
            SLOT(player, PLAYER_EFFECTS).flags |= 0x20000;
        }
        if (DUEL.phase == MAIN_PHASE_1) {
            SLOT(DUEL.turnPlayer, PLAYER_EFFECTS).flags |= 0x100000;
        }
        if (!faceUp) {
            if (player == gOv002_DuelInfo.localPlayer) {
                Ov002_AddToDuelRecord(0x15, 1);
                Ov002_AddToDuelRecord(0x1c, 1);
            }
            Ov002_StartScreenCommand(0x1c, player, slot, battlePosition);
        }
        COMMAND_QUEUE.step++;
        break;
    case 3:
        if (Ov002_IsScreenCommandBusy(0x1c) == 0) {
            COMMAND_QUEUE.active = 0;
        }
        break;
    }
}
