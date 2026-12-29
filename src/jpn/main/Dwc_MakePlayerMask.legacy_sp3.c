#include "../game/dwc_status.h"

int Dwc_MakePlayerMask(unsigned char *arr, int count) {
    int mask = 0;
    int i;

    for (i = 0; i < count; i++) {
        mask |= 1 << arr[i];
    }
    return mask;
}
