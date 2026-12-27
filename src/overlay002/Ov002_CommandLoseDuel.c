#include "game/ov002_command.h"

struct Battle {
    int field0, side;
    char pad[0x220];
    int code;
};
extern struct Battle data_ov002_022cd73c;
extern int Ov002_StartScreenCommand(int command, int args, int b, int c);
extern int Ov002_IsScreenCommandBusy(int screen);

void Ov002_CommandLoseDuel(void) {
    int player = COMMAND_PLAYER;
    int result = COMMAND.a;

    switch (COMMAND_QUEUE.step) {
    case 0:
        if (result != 0xb) {
            Ov002_StartScreenCommand(0x30, player, result, 0);
        }
        Ov002_StartScreenCommand(0xd, player, 0, 0);
        COMMAND_QUEUE.step++;
        break;
    case 1:
        if (result != 0xb && Ov002_IsScreenCommandBusy(0x30) != 0) {
            return;
        }
        DUEL.players[player & 1].lifePoints = 0;
        DUEL.players[(1 - player) & 1].result = result;
        DUEL.over = 1;
        DUEL.winner = player == data_ov002_022cd73c.side ? 2 : 1;
        data_ov002_022cd73c.code = result;
        COMMAND_QUEUE.active = 0;
        break;
    }
}
