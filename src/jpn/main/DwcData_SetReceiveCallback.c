#include "../game/dwc_data.h"
#include "../game/dwc_match.h"

int DwcData_SetReceiveCallback(int callback) {
    DwcDataWork *work = gDwcDataWork;
    if (work == 0) {
        return 0;
    }
    work->receiveCallback = (void (*)(int, void *, int))callback;
    return 1;
}
