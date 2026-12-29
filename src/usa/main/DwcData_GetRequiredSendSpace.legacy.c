#include "../game/dwc_data.h"

int DwcData_GetRequiredSendSpace(int kind) {
    switch (kind) {
    case 2:
    case 3:
    case 4:
        return 0xc;
    default:
        return 8;
    }
}
