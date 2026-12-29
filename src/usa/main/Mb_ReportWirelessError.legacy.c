#include "../game/download_play.h"

void Mb_ReportWirelessError(unsigned short command, int result) {
    MbFailedCall call;

    if (result == WM_ERRCODE_OPERATING) {
        return;
    }
    if (result == WM_ERRCODE_SUCCESS) {
        return;
    }
    call.command = command;
    call.result = result;
    gMbCommWork->eventCallback(MB_EVENT_CALL_FAILED, &call);
}
