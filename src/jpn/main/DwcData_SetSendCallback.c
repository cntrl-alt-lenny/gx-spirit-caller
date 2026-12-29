#include "../game/dwc_data.h"
#include "../game/dwc_match.h"

int DwcData_SetSendCallback(int callback) {
    DwcDataWork *work = gDwcDataWork;
    if (work == 0) {
        return 0;
    }
    work->sendCallback = (void (*)(int, int))callback;
    return 1;
}
