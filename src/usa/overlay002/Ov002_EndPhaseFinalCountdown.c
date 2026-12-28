#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "game/card_ids.h"

extern int Ov002_GetSlotEffectValue(int player, int slot, int effectId);
extern void Ov002_QueueCommand(unsigned short command, unsigned short a, unsigned short b,
        unsigned short c);
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);

int Ov002_EndPhaseFinalCountdown(int side) {
    int i;
    int startTurn;
    int elapsed;

    for (i = 0; i < 2; i++) {
        startTurn = Ov002_GetSlotEffectValue(side, PLAYER_EFFECTS, FINAL_COUNTDOWN);
        if (startTurn >= 0) {
            elapsed = DUEL.turnCount + 1 - startTurn;
            Ov002_QueueCommand((side != 0 ? DUEL_CMD_PLAYER_BIT : 0) | DUEL_CMD_UPDATE_COUNTER,
                    FINAL_COUNTDOWN, 1, elapsed);
            if (elapsed >= 20) {
                Ov002_AddPlayerEffect(side, FINAL_COUNTDOWN, 1, 1);
            }
        }
        side ^= 1;
    }
    return 1;
}
