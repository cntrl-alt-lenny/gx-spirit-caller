#include "../game/ov002_chain.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_command.h"
#include "../game/ov002_selection.h"
#include "../game/ov002_battle.h"

extern char data_ov002_022cd23c[], data_ov002_022cdb98[];
extern void Ov002_ClearDuelBytes(void *dst, int size);

void Ov002_ResetDuelState(void) {
    Ov002_ClearDuelBytes(&DUEL.players[0], sizeof(DUEL));
    Ov002_ClearDuelBytes(data_ov002_022cdb98, 0x610);
    Ov002_ClearDuelBytes(&COMMAND_QUEUE, sizeof(COMMAND_QUEUE));
    Ov002_ClearDuelBytes(&data_ov002_022cd220, sizeof(data_ov002_022cd220));
    Ov002_ClearDuelBytes(&EFFECTS, sizeof(EFFECTS));
    Ov002_ClearDuelBytes(&BATTLE, sizeof(BATTLE));
    Ov002_ClearDuelBytes(data_ov002_022cd23c, 0xd8);
    Ov002_ClearDuelBytes(&data_ov002_022cd444, 0x218);
    Ov002_ClearDuelBytes(&LINK_BUFFER, sizeof(LINK_BUFFER));
    if (DUEL_INFO.playerType[0] == REMOTE_PLAYER || DUEL_INFO.playerType[1] == REMOTE_PLAYER) {
        DUEL.linked = 1;
    }
    DUEL.phase = 7;
    DUEL_INFO.winner = 0;
    DUEL_INFO.result = 0;
}
