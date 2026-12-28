/* Wifi_InitLinkTask — subsystem init: zero fields + chained setup calls */
#include "../game/packet_queue.h"
#include "../game/wifi_session.h"

extern void Wifi_SetLinkTask(LinkTask *task);
extern void OS_HaltForever(void);
extern void Task_ClearMemory(void *self, int n);
extern void *Wifi_AllocQueueMemory(int a, int b);
extern void Link_FreeMemory(void *p);
extern void Wifi_QueueReceivedPackets(int ctx, unsigned char *buf, unsigned int size);
extern void Wifi_HandleDisconnect(int error, int isLocal, int isHost, int playerId,
                                  int friendIndex);
extern void Wifi_UpdateLinkTaskBit(int idx, int set, char *location);
extern void Wifi_StoreLinkIndexPlusOne(int p, int idx);

int Wifi_InitLinkTask(LinkTask *task)
{
    Wifi_SetLinkTask(task);
    task->isStopRequested = 0;
    task->unk34 = 0;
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
    Wifi_SetFriendStatusCallback(Wifi_GetSession(), Wifi_UpdateLinkTaskBit);
    Wifi_SetFriendRemovedCallback(Wifi_GetSession(), Wifi_StoreLinkIndexPlusOne);
    Task_ClearMemory(task->sendBuffer, LINK_BUFFER_SIZE);
    return 0;
}
