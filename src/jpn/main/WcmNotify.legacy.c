#include "../game/library_objects.h"

extern WcmWork *gWcmWork;

/* Defined with unsigned short id and result; int here, or the call would narrow them. */
extern void WcmNotifyEx(int id, int result, int bssDesc, int detail, int line);

void WcmNotify(int result, int bssDesc, int detail, int line) {
    short notice = gWcmWork->notifyId;

    gWcmWork->notifyId = 0;
    WcmNotifyEx(notice, result, bssDesc, detail, line);
}
