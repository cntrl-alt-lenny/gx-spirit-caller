#include "../game/ov002_command.h"

extern struct {
    char _pad0[4];
    int localPlayer;
} data_ov002_022cd65c;

extern void Ov002_SetDuelRecord(int id, int value);
extern int Ov002_StartScreenCommand(int command, int args, int b, int c);

void Ov002_CommandChangeTurn(void) {
    int outgoingPlayer = COMMAND_PLAYER;
    int localPlayer;

    DUEL.turnPlayer ^= 1;
    DUEL.turnCount += 1;
    DUEL.turnStep = 0;
    DUEL.stepState = 0;
    DUEL.phase = 7;
    localPlayer = data_ov002_022cd65c.localPlayer;
    Ov002_SetDuelRecord(0x38, DUEL.players[localPlayer & 1].lifePoints <
                                      DUEL.players[(localPlayer ^ 1) & 1].lifePoints);
    Ov002_StartScreenCommand(5, 1 - outgoingPlayer, 0, 0);
    COMMAND_QUEUE.active = 0;
}
