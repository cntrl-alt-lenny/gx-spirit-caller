/* Tells the callback about an event, if there is one. */
#include "game/wcm_state.h"
#include "game/wcm_event.h"
#include "game/library_objects.h"

void WcmNotifyEx(int id, int result, int payload, int detail, int line) {
    WcmNotification ev;
    if (gWcmWork->notify == 0) {
        return;
    }
    ev.type = id;
    ev.payload = payload;
    ev.detail = detail;
    ev.line = line;
    ev.result = result;
    gWcmWork->notify(&ev);
}
