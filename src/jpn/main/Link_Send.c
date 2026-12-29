#include "../game/wifi_link.h"

struct LinkSendList;                /* game/wifi_session.h */

extern int Wireless_Send(int channel, void *buffer, int size);
extern void Link_DoNothingAfterSend(int result, int id, unsigned short channel,
                                    unsigned short sender);

int Link_Send(int channel, void *data, int size) {
    int mode = Link_ReadKind();

    switch (mode) {
    case 1:
        return Wireless_Send(channel, data, size);
    case 2: {
        struct LinkSendList *work = SendQueue_GetCurrent();
        void *buffer = SendQueue_AllocCleared(work, size);
        struct LinkSendList *c;
        int d, result;

        MI_CpuCopyBytes(data, buffer, size);

        c = SendQueue_GetCurrent();
        d = Dwc_GetLocalPlayerId();
        result = Link_QueueSend(c, channel, d, 0, size, buffer, Link_DoNothingAfterSend);
        return result != -1;
    }
    }
    return 0;
}
