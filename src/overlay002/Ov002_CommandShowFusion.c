#include "game/ov002_duel_info.h"
#include "game/ov002_duel.h"
#include "game/ov002_command.h"
#include "game/card_ids.h"
#include "game/ov002_display_commands.h"
#include "game/ov002_effects.h"
#include "game/ov002_list_actions.h"
#include "game/ov002_records.h"
#include "game/ov002_screen.h"

#include "game/ov002_screen_command.h"

void Ov002_CommandShowFusion(void) {
    int player = COMMAND_PLAYER;
    int state = COMMAND_QUEUE.step;
    int cardId = COMMAND.a;
    int fusionCopy = COMMAND.b;
    int materialCount = COMMAND.c;

    switch (state) {
    case 0:
        Ov002_StartScreenCommand(SCREEN_NOTICE_FUSION, player, cardId, 0);
        COMMAND_QUEUE.step = COMMAND_QUEUE.step + 1;
        return;

    case 1: {
        int i;
        if (Ov002_IsScreenCommandBusy(SCREEN_NOTICE_FUSION) != 0) {
            return;
        }
        Ov002_StartScreenCommand(SCREEN_FUSION, player, fusionCopy, materialCount);
        for (i = 0; i < materialCount; i++) {
            Ov002CardWord *ownerCard = Ov002_GetListCard(i);
            Ov002CardWord *indexCard = Ov002_GetListCard(i);
            int materialCopy = (int)indexCard->index * 2 + ownerCard->player;
            Ov002_AppendCopyEffect(fusionCopy, 3, POLYMERIZATION, materialCopy);
        }
        COMMAND_QUEUE.step = COMMAND_QUEUE.step + 1;
        return;
    }

    default:
        if (Ov002_IsScreenCommandBusy(SCREEN_FUSION) != 0) {
            return;
        }
        if (player == gOv002_DuelInfo.localPlayer) {
            Ov002_AddToDuelRecord(0x23, 1);
        }
        COMMAND_QUEUE.active = 0;
    }
}
