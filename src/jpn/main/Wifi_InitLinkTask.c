#include "../game/wifi_link.h"
#include "../game/packet_queue.h"
#include "../game/wifi_session.h"

extern void Wifi_SetLinkTask(LinkTask *task);
extern void OS_HaltForever(void);

int Wifi_InitLinkTask(LinkTask *task) {
    Wifi_SetLinkTask(task);
    task->isStopRequested = 0;
    task->wasMatchConnected = 0;
    task->pendingMask = 0;
    task->sendSize = 0;
    if (Wifi_SetUpGameSession(task) < 0) {
        OS_HaltForever();
        return -1;
    }
    PacketQueue_Create(PacketQueue_GetCurrent(), Wifi_AllocQueueMemory, Link_FreeMemory, 0x800);
    SendQueue_Create(SendQueue_GetCurrent(), Wifi_AllocQueueMemory, Link_FreeMemory);
    Wifi_SetReceiveCallback(Wifi_GetSession(), Wifi_QueueReceivedPackets);
    Wifi_SetDisconnectCallback(Wifi_GetSession(), Wifi_HandleDisconnect);
    Wifi_SetFriendStatusCallback(Wifi_GetSession(), Wifi_UpdateFriendOnlineFlag);
    Wifi_SetFriendRemovedCallback(Wifi_GetSession(), Wifi_RecordDuplicateFriend);
    Task_ClearMemory(task->sendBuffer, LINK_BUFFER_SIZE);
    return 0;
}
