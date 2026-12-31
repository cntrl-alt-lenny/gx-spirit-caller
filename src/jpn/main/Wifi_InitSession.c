#include "../game/link_packets.h"
#include "../game/wifi_data.h"
#include "../game/wifi_link.h"
#include <nitro/mi.h>

#include "../game/wifi_session.h"

#define MAX_FRIEND_RECORDS 64

#include "../game/wifi_settings.h"
#include "../game/dwc_memory.h"

extern int Wifi_AllocateFriendList(WifiSession *session, int count);

/* Makes the session, unless one is given, and reads the saved Wi-Fi settings. Returns below 0 when
 * memory is short or the settings cannot be read. */
int Wifi_InitSession(WifiSession *session, int friendCount, void *(*alloc)(int size, int align),
                     void (*free)(void *block)) {
    int result;

    if (session == 0) {
        session = alloc(sizeof(WifiSession), 4);
        if (session == 0) {
            return -1;
        }
        MI_CpuFill8(session, 0, sizeof(WifiSession));
        session->alloc = alloc;
        if (friendCount > MAX_FRIEND_RECORDS) {
            friendCount = MAX_FRIEND_RECORDS;
        }
        session->free = free;
        session->timeout = 30000;
        session->friendCount = friendCount;
        if (Wifi_AllocateFriendList(session, friendCount) < 0) {
            return -1;
        }
        Wifi_SetSession(session);
    }
    Link_SetKind(2);
    result = gWifiUserInfoStatus;
    if (result < 0) {
        result = Wifi_InitSavedSettings(alloc, free, 0);
    }
    Dwc_SetMemoryCallbacks(Wifi_AllocateSessionMemory, Wifi_FreeSessionMemory);
    return result;
}
