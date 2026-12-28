/* Mb_InitParentSession: clears what belongs to children and games and starts as a parent. */
#include "../game/download_play.h"
#include <nitro/mi.h>
#include <nitro/os_irq.h>
#include <nitro/pxi.h>

int Mb_InitParentSession(int channel) {
    int irq, i, result;
    MbChildEventCallback callback;

    irq = OS_DisableIrq();
    gMbCommWork->parameter.channel = channel;
    gMbWirelessBuffer = ((unsigned int)gMbWork + sizeof(MbWork) + 0x1f) & ~0x1f;
    callback = gMbWork->childEventCallback;
    /* from `children` to the end, but for the callback */
    MIi_CpuClear16(0, gMbWork->children, MB_WORK_SIZE - (int)&((MbWork *)0)->children);
    Mb_SetChildEventCallback(callback);
    gMbWork->blockSize = gMbCommWork->parentPacketSize - MB_PACKET_HEADER_SIZE;
    Mb_SetPieceSizes(gMbCommWork->childPacketSize);
    MBi_SetParentPieceBuffer(&gMbWork->pieces);
    for (i = 0; i < MB_CHILD_COUNT; i++) {
        gMbWork->childStates[i] = MB_CHILD_NONE;
        gMbWork->childGames[i] = MB_NO_GAME;
    }
    gMbWork->gameCount = 0;
    MIi_CpuClear16(0, gMbWork->games, sizeof(gMbWork->games));
    MI_CpuFill8(gMbWork->childRequests, 0, sizeof(gMbWork->childRequests));
    gMbCommWork->role = MB_ROLE_PARENT;
    gMbCommWork->eventCallback = Mb_HandleParentEvent;
    gMbCommWork->wirelessCallback = Mb_HandleParentWirelessEvent;
    gMbCommWork->parameter.parentPacketSize = gMbCommWork->parentPacketSize;
    gMbCommWork->sendBufferSize = (gMbCommWork->parameter.parentPacketSize + 0x23) & ~0x1f;
    gMbCommWork->parameter.childPacketSize = gMbCommWork->childPacketSize;
    gMbCommWork->receiveBufferSize =
        (((gMbCommWork->parameter.childPacketSize + 14) * MB_CHILD_COUNT + 0x29) & ~0x1f) * 2;
    MB_InitSendGameInfoStatus();
    result = Mb_StartWireless();
    OS_RestoreIrq(irq);
    gMbWork->unk74c8 = PXI_IsCallbackReady(15, 1);
    return result;
}
