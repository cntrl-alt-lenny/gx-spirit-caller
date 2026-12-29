#include "../game/wifi_link.h"
#include "../game/packet_queue.h"

struct WifiSession;                 /* both: game/wifi_session.h */
struct LinkSendList;

extern void Wifi_Shutdown(struct WifiSession *session);
struct LinkTask;
extern void Wifi_SetLinkTask(struct LinkTask *task);

/* Shuts the link down. It is the check function of the link task's node. The original sets no
 * result; it counts only for a node with flag 0x8000. */
struct TaskNode;
int Wifi_ShutdownLink(struct TaskNode *node) {
    Wifi_Shutdown(Wifi_GetSession());
    PacketQueue_Free(PacketQueue_GetCurrent());
    SendQueue_Free(SendQueue_GetCurrent());
    Wifi_SetLinkTask(0);
}
