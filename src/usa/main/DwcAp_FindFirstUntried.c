#include "../game/dwc_ap_scan.h"
#include "../game/dwc_session.h"

unsigned char DwcAp_FindFirstUntried(void *data) {
    DwcApWork *work = data;
    unsigned char count = work->foundCount;
    unsigned char result = 0;
    unsigned char i = result;
    if (i < count) {
        do {
            if (work->foundState[i].isDone == 0) {
                result = i;
                break;
            }
            i = i + 1;
        } while (i < count);
    }
    return result;
}
