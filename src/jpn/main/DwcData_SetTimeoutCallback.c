#include "../game/dwc_data.h"
#include "../game/dwc_match.h"

int DwcData_SetTimeoutCallback(int callback) {
    DwcDataWork *work = gDwcDataWork;
    if (work == 0) {
        return 0;
    }
    work->timeoutCallback = (void (*)(int))callback;
    return 1;
}
