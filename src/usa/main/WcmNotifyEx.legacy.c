/* WcmNotifyEx: pack a 5-field event and pass it to the callback stored at
 * gWcmWork + 0x227c, if one is registered. */
#include "../game/library_objects.h"

typedef struct {
    unsigned short id;
    unsigned short result;
    int payload;
    int detail;
    int line;
} Event;
extern WcmWork *gWcmWork;

void WcmNotifyEx(int id, int result, int payload, int detail, int line) {
    Event ev;
    if (gWcmWork->notify == 0) {
        return;
    }
    ev.id = id;
    ev.payload = payload;
    ev.detail = detail;
    ev.line = line;
    ev.result = result;
    gWcmWork->notify(&ev);
}
