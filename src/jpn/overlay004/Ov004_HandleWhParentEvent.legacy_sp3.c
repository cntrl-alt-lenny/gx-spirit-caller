#include "ov004_wifi.h"

extern const char gOv004_WhNewChildText[];    /* "StartParent - new child (aid %x) connected\n" */
extern const char gOv004_WhChildLeftText[];    /* "StartParent - child (aid %x) disconnected\n" */

/* Start exchanging packets or update the set of connected consoles. */
void Ov004_HandleWhParentEvent(union WmEvent *event) {
    HostNotice *notice = &event->host;
    u16 consoleBit = 1 << notice->consoleNumber;

    if (notice->failure != RADIO_OK) {
        Ov004_SetWhError(notice->failure);
        Ov004_SetWhState(RADIO_FAILED);
        return;
    }
    switch (notice->event) {
    case CONSOLE_JOINED:
        if (gOv004_WhTrace) {
            gOv004_WhTrace(RADIO_LOG_BIT, gOv004_WhNewChildText, notice->consoleNumber);
        }
        if (gOv004_WhWork->allowJoin) {
            if (!gOv004_WhWork->allowJoin(notice)) {
                int result = WM_Disconnect(0, notice->consoleNumber);

                if (result != RADIO_ACCEPTED) {
                    Ov004_SetWhError(result);
                    Ov004_SetWhState(RADIO_FAILED);
                }
                return;
            }
        }
        gOv004_WhWork->onlineMask |= consoleBit;
        return;
    case CONSOLE_LEFT:
        if (gOv004_WhTrace) {
            gOv004_WhTrace(RADIO_LOG_BIT, gOv004_WhChildLeftText, notice->consoleNumber);
        }
        gOv004_WhWork->onlineMask &= ~consoleBit;
        return;
    case HOST_READY:
        if (!Ov004_StartWhMp()) {
            Ov004_SetWhState(RADIO_FAILED);
        }
        return;
    case HOST_IGNORED_2:
        return;
    default:
        if (gOv004_WhTrace) {
            gOv004_WhTrace(RADIO_LOG_BIT, gOv004_WhUnknownIndicateText, notice->event);
        }
        return;
    }
}
