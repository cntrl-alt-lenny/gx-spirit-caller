#include "ov004_wifi.h"

int Ov004_GetSlotStatus(int index) {
    return gOv004_Settings->pages[index].data.status;
}
