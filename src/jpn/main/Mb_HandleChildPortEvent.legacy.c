#include "../game/download_play.h"

void Mb_HandleChildPortEvent(WmEvent *event) {
    if (event->head.error != WM_ERRCODE_SUCCESS) {
        return;
    }
    switch (event->head.state) {
    case WM_STATECODE_CONNECTED:
    case WM_STATECODE_DISCONNECTED:
        break;
    case WM_STATECODE_PORT_RECV:
        gMbCommWork->eventCallback(MB_EVENT_CHILD_RECEIVED, event);
        break;
    case WM_STATECODE_PORT_INIT:
    case WM_STATECODE_DISCONNECTED_FROM_MYSELF:
        break;
    default:
        break;
    }
}
