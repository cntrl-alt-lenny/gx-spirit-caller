/* Mb_HandleParentEvent: the parent's MbLink.eventCallback. */
#include "../game/download_play.h"
#include <nitro/mi.h>

typedef unsigned char u8;

void Mb_HandleParentEvent(int event, void *data) {
    WmParentEvent *child = data;
    MbFailedCall *failed = data;

    switch (event) {
    case MB_EVENT_ENDED:
        break;
    case MB_EVENT_READY:
        Mb_SetChildState(0, MB_CHILD_PARENT_READY, data);
        break;
    case MB_EVENT_CHILD_JOINED:
        if (child->aid && child->aid < 16) {
            Mb_SetChildState(child->aid, MB_CHILD_CONNECTED, data);
        }
        break;
    case MB_EVENT_CHILD_LEFT:
        if (child->aid && child->aid < 16) {
            gMbWork->unk148a[child->aid - 1] = 0;
            MI_CpuFill8(&gMbWork->gameIds[child->aid - 1], 0, sizeof(gMbWork->gameIds[0]));
            MI_CpuFill8(&gMbWork->children[child->aid - 1], 0, sizeof(MbPlayer));
            Mb_ClearChildPieces(child->aid);
            gMbWork->childRequests[child->aid - 1] = MB_REQUEST_NONE;
            {
                int aid = child->aid;
                int index = aid - 1;
                int game = gMbWork->childGames[index];

                if (game != MB_NO_GAME) {
                    int slot = (u8)game;
                    int others = ~(1 << aid);

                    MB_GAME(slot).joinedAids &= others;
                    MB_GAME(slot).changedAids |= 1 << aid;
                    gMbWork->childGames[index] = MB_NO_GAME;
                    MB_GAME(slot).downloadingAids &= others;
                }
            }
            if (gMbWork->acceptedAids & (1 << child->aid)) {
                --gMbWork->acceptedCount;
                gMbWork->acceptedAids &= ~(1 << child->aid);
            }
            if (gMbWork->childStates[child->aid - 1] == MB_CHILD_BOOTING) {
                Mb_SetChildState(child->aid, MB_CHILD_STARTED, 0);
            }
            Mb_SetChildState(child->aid, MB_CHILD_LEFT, data);
            gMbWork->childStates[child->aid - 1] = MB_CHILD_NONE;
        }
        break;
    case MB_EVENT_PARENT_RECEIVED:
        Mb_ProcessChildPackets(data);
        break;
    case MB_EVENT_MAY_SEND:
        Mb_SendNextPacket();
        break;
    case MB_EVENT_BEACON_SENT: {
        u8 i;
        int gameGroup;
        unsigned short groupId;

        for (i = 0; i < MB_GAME_COUNT; i++) {
            if (gMbWork->games[i].isActive && gMbWork->games[i].changedAids) {
                Mb_UpdateRosterAndMemberMask((unsigned char *)&gMbWork->games[i].info, gMbWork->children,
                    gMbWork->games[i].joinedAids, gMbWork->games[i].changedAids);
                gMbWork->games[i].changedAids = 0;
            }
        }
        gameGroup = Mb_GetGameGroupId();
        groupId = Mb_GetTemporaryGroupId();
        Mb_UpdateGameInfo(gameGroup, groupId, Mb_GetGameInfoFlags());
        break;
    }
    case MB_EVENT_CALL_FAILED:
        switch (failed->result) {
        case WM_ERRCODE_FAILED:
        case WM_ERRCODE_WM_DISABLE:
        case WM_ERRCODE_NO_DATASET:
        case WM_ERRCODE_INVALID_PARAM:
        case WM_ERRCODE_FIFO_ERROR:
        case WM_ERRCODE_TIMEOUT:
            Mb_ReportError(0, 9);
            break;
        case WM_ERRCODE_SUCCESS:
        case WM_ERRCODE_OPERATING:
        case WM_ERRCODE_ILLEGAL_STATE:
        case WM_ERRCODE_NO_CHILD:
        case WM_ERRCODE_SEND_QUEUE_FULL:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        default:
            Mb_ReportError(0, 8);
            break;
        }
        break;
    case MB_EVENT_WIRELESS_ERROR:
        switch (((WmEvent *)data)->head.command) {
        case WM_COMMAND_INITIALIZE:
        case WM_COMMAND_SET_PARENT_PARAMETER:
        case WM_COMMAND_START_PARENT:
        case WM_COMMAND_DISCONNECT:
        case WM_COMMAND_START_MP:
        case WM_COMMAND_SET_MP_DATA:
        case 17:
        case WM_COMMAND_SET_DCF_DATA:
        case 21:
        case WM_COMMAND_SET_BEACON_INDICATION:
        case WM_COMMAND_SET_LIFE_TIME:
            Mb_ReportError(0, 9);
            break;
        case WM_COMMAND_RESET:
        case WM_COMMAND_END:
        case WM_COMMAND_ENABLE:
        case 4:
        case 5:
        case 6:
        case 9:
        case WM_COMMAND_START_SCAN:
        case WM_COMMAND_END_SCAN:
        case WM_COMMAND_START_CONNECT:
        case WM_COMMAND_END_MP:
        case WM_COMMAND_END_DCF:
        case 20:
        case 22:
        case 23:
        case WM_COMMAND_SET_GAME_INFO:
        case 26:
        case 27:
        case 28:
        default:
            Mb_ReportError(0, 8);
            break;
        }
        break;
    }
    if (event == MB_EVENT_ENDED) {
        MbChildEventCallback callback = gMbWork->childEventCallback;

        MIi_CpuClearFast(0, gMbWork, sizeof(MbWork));
        gMbWork = 0;
        if (callback) {
            callback(0, MB_CHILD_ENDED, 0);
        }
    }
}
