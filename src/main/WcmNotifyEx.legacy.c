/* WcmNotifyEx: pack a 5-field event and pass it to the callback stored at
 * gWcmWork + 0x227c, if one is registered. */
typedef struct {
    unsigned short a;
    unsigned short b;
    int c;
    int d;
    int e;
} Event;
typedef void (*EventCb)(Event *ev);
typedef struct {
    unsigned char _pad_00[0x227c];
    EventCb cb;
} Block;
extern Block *gWcmWork;

void WcmNotifyEx(unsigned short id, unsigned short result, int bssDesc, int detail, int line) {
    Event ev;
    if (gWcmWork->cb == 0) {
        return;
    }
    ev.a = id;
    ev.c = bssDesc;
    ev.d = detail;
    ev.e = line;
    ev.b = result;
    gWcmWork->cb(&ev);
}
