#include "../game/ov002_records.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_command.h"
#include "../game/ov002_selection.h"
#include "../game/ov002_battle.h"

extern char gOv002_CardList[];
extern void Ov002_ClearDuelBytes(void *dst, int size);

void Ov002_ResetDuelState(void) {
    Ov002_ClearDuelBytes(&DUEL.players[0], sizeof(DUEL));
    Ov002_ClearDuelBytes(gOv002_CardList, 0x610);
    Ov002_ClearDuelBytes(&COMMAND_QUEUE, sizeof(COMMAND_QUEUE));
    Ov002_ClearDuelBytes(&gOv002_Selection, sizeof(gOv002_Selection));
    Ov002_ClearDuelBytes(&EFFECTS, sizeof(EFFECTS));
    Ov002_ClearDuelBytes(&BATTLE, sizeof(BATTLE));
    Ov002_ClearDuelBytes(&gOv002_DuelRecordCounters, sizeof(gOv002_DuelRecordCounters));
    Ov002_ClearDuelBytes(&gOv002_AiState, 0x218);
    Ov002_ClearDuelBytes(&LINK_BUFFER, sizeof(LINK_BUFFER));
    if (DUEL_INFO.playerType[0] == REMOTE_PLAYER || DUEL_INFO.playerType[1] == REMOTE_PLAYER) {
        DUEL.linked = 1;
    }
    DUEL.phase = 7;
    DUEL_INFO.winner = 0;
    DUEL_INFO.result = 0;
}
