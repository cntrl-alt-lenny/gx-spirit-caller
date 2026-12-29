#include "../game/wcm_state.h"
#include "../game/wireless_scan.h"
#include "../game/library_objects.h"

/* The event stores the low 16 bits of id and result. */
extern void WcmNotifyEx(int id, int result, int payload, int detail, int line);

void WcmNotify(int result, int bssDesc, int detail, int line) {
    short notice = gWcmWork->notifyId;

    gWcmWork->notifyId = 0;
    WcmNotifyEx(notice, result, bssDesc, detail, line);
}
