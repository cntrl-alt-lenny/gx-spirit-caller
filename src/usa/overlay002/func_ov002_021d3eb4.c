/* Ov002_CommandLoseDuel: handle the command that ends the duel because one player has lost. */
#include "../game/ov002_duel.h"

struct State { u16 flags, code; char pad[0x808]; int active, state; };
struct Battle { int field0, side; };
extern struct State gOv002_CommandQueue;
extern struct Battle gOv002_DuelInfo;
extern int Ov002_StartScreenCommand(int a, int b, int c, int d);
extern int Ov002_IsScreenCommandBusy(int arg);
void Ov002_CommandLoseDuel(void) {
    int player = (gOv002_CommandQueue.flags & 0x8000) ? 1 : 0;
    int code = gOv002_CommandQueue.code;
    switch (gOv002_CommandQueue.state) {
    case 0:
        if (code != 0xb) Ov002_StartScreenCommand(0x30, player, code, 0);
        Ov002_StartScreenCommand(0xd, player, 0, 0);
        gOv002_CommandQueue.state++;
        break;
    case 1:
        if (code != 0xb && Ov002_IsScreenCommandBusy(0x30) != 0) return;
        gOv002_Duel.players[player & 1].lifePoints = 0;
        gOv002_Duel.players[(1 - player) & 1].result = code;
        gOv002_Duel.over = 1;
        gOv002_Duel.winner = player == gOv002_DuelInfo.side ? 2 : 1;
        gOv002_CommandQueue.active = 0;
        break;
    }
}
