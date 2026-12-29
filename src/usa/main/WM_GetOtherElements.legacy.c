#include "../game/wireless_scan.h"
#include "game/wm_scan.h"

/* Skip game descriptors. Discard the list if the 8-bit running length exceeds the 8-bit bound. */
ElementList WM_GetOtherElements(ScannedNetwork *input) {
    ElementList result;
    unsigned char *element;
    int i;
    unsigned char available;
    unsigned char bytesRead;

    if (input->gameBytes != 0) {
        result.count = 0;
        return result;
    }
    result.count = input->elementCount;
    if (result.count == 0) {
        return result;
    }
    if (result.count > sizeof(result.entries) / sizeof(result.entries[0])) {
        result.count = sizeof(result.entries) / sizeof(result.entries[0]);
    }
    bytesRead = 0;
    element = input->elements;
    available = input->lengthInHalfwords * 2 - 0x40;
    for (i = 0; i < result.count; i++) {
        unsigned char length;

        result.entries[i].type = element[0];
        result.entries[i].length = element[1];
        result.entries[i].data = element + 2;
        length = result.entries[i].length + 2;
        bytesRead += length;
        if (bytesRead > available) {
            result.count = 0;
            return result;
        }
        element += length;
    }
    return result;
}
