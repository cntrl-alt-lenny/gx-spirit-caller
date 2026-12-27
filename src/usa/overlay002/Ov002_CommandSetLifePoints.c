#include "../game/ov002_command.h"

extern int data_ov002_022cd65c[];

extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern int Ov002_IsScreenCommandBusy(int screen);
extern void Ov002_SetDuelRecord(int id, int value);
extern void Ov002_UpdateDuelRecordMax(int id, int value);

void Ov002_CommandSetLifePoints(void) {
    int player = COMMAND_PLAYER;
    int lifePoints = COMMAND.a;
    int previous;

    switch (COMMAND_QUEUE.step) {
    case 0:
        Ov002_StartScreenCommand(13, player, lifePoints, 0);
        ++COMMAND_QUEUE.step;
        break;
    case 1:
        if (Ov002_IsScreenCommandBusy(13) != 0) {
            return;
        }
        previous = DUEL.players[player & 1].lifePoints;
        DUEL.players[player & 1].lifePoints = lifePoints;
        if (player == data_ov002_022cd65c[1] && DUEL.players[player & 1].lifePoints < previous) {
            Ov002_SetDuelRecord(54, 1);
        }
        Ov002_UpdateDuelRecordMax(19, DUEL.players[data_ov002_022cd65c[1] & 1].lifePoints);
        Ov002_UpdateDuelRecordMax(
                20, DUEL.players[(data_ov002_022cd65c[1] ^ 1) & 1].lifePoints -
                                    DUEL.players[data_ov002_022cd65c[1] & 1].lifePoints);
        COMMAND_QUEUE.active = 0;
        break;
    }
}
