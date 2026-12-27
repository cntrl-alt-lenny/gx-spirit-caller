/* Ov002_CommandLoseDuel: handle the command that ends the duel because one player has lost. */
#include "../game/ov002_duel.h"

struct State { u16 flags, code; char pad[0x808]; int active, state; };
struct Battle { int field0, side; };
extern struct State data_ov002_022ce870;
extern struct Battle data_ov002_022cd65c;
extern int Ov002_StartScreenCommand(int a, int b, int c, int d);
extern int Ov002_IsScreenCommandBusy(int arg);
void Ov002_CommandLoseDuel(void) {
    int player = (data_ov002_022ce870.flags & 0x8000) ? 1 : 0;
    int code = data_ov002_022ce870.code;
    switch (data_ov002_022ce870.state) {
    case 0:
        if (code != 0xb) Ov002_StartScreenCommand(0x30, player, code, 0);
        Ov002_StartScreenCommand(0xd, player, 0, 0);
        data_ov002_022ce870.state++;
        break;
    case 1:
        if (code != 0xb && Ov002_IsScreenCommandBusy(0x30) != 0) return;
        data_ov002_022cf08c.players[player & 1].lifePoints = 0;
        data_ov002_022cf08c.players[(1 - player) & 1].result = code;
        data_ov002_022cf08c.over = 1;
        data_ov002_022cf08c.winner = player == data_ov002_022cd65c.side ? 2 : 1;
        data_ov002_022ce870.active = 0;
        break;
    }
}
