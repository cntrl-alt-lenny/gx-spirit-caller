#include "../game/ov002_turn.h"
#include "game/card_ids.h"

extern int data_ov002_022cd444;
extern int Ov002_SlotHasEffect(int player, int slot, int effectId);
extern void Ov002_QueueCommand(unsigned short command, unsigned short, unsigned short,
        unsigned short);
extern void Ov002_QueueSetPlayerFlag(int player, int bit, int enabled);
extern void Ov002_ClearDuelBytes(void *dst, int size);

int Ov002_StartTurn(void) {
    int side = DUEL.turnPlayer;

    switch (DUEL.stepState) {
    case 0:
        Ov002_QueueCommand(
                (side != 0 ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_WAIT_FOR_TURN_DISPLAY, 0, 0, 0);
        if (PLAYER_TYPE[side] == COMPUTER_PLAYER) {
            Ov002_ClearDuelBytes(&data_ov002_022cd444, 0x218);
        }
        DUEL.stepState++;
        return 0;
    case 1:
        if (Ov002_SlotHasEffect(side, PLAYER_EFFECTS, GAMBLE) != 0) {
            Ov002_QueueSetPlayerFlag(side, 0x18, 1);
        }
        if (DUEL.duelKind != 1 && DUEL.turnCount == DUEL.timeUpTurn + 1) {
            Ov002_QueueCommand(
                    (side != 0 ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_SHOW_TIME_UP, 1, 0, 0);
        }
        if (DUEL.turnCount == DUEL.timeUpTurn + 4) {
            Ov002_QueueCommand(
                    (side != 0 ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_SHOW_TIME_UP, 2, 0, 0);
        }
        break;
    }
    return 1;
}
