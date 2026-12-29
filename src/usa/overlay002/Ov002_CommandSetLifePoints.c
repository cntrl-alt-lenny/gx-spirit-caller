#include "../game/ov002_duel_info.h"
#include "../game/ov002_command.h"
#include "../game/ov002_records.h"
#include "../game/ov002_screen.h"

#include "../game/ov002_screen_command.h"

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
        if (player == gOv002_DuelInfo.localPlayer &&
                DUEL.players[player & 1].lifePoints < previous) {
            Ov002_SetDuelRecord(54, 1);
        }
        Ov002_UpdateDuelRecordMax(19, DUEL.players[gOv002_DuelInfo.localPlayer & 1].lifePoints);
        Ov002_UpdateDuelRecordMax(
                20, DUEL.players[(gOv002_DuelInfo.localPlayer ^ 1) & 1].lifePoints -
                                    DUEL.players[gOv002_DuelInfo.localPlayer & 1].lifePoints);
        COMMAND_QUEUE.active = 0;
        break;
    }
}
