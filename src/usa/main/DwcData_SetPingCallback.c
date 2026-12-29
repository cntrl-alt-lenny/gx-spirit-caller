/* Return zero if the data work area is unavailable. */

#include "../game/dwc_data.h"
#include "../game/dwc_match.h"

int DwcData_SetPingCallback(int callback) {
    DwcDataWork *work = gDwcDataWork;
    if (work == 0) {
        return 0;
    }
    work->pingCallback = (void (*)(int, int))callback;
    return 1;
}
