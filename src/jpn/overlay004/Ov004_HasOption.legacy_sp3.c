#include "ov004_wifi.h"

int Ov004_HasOption(u32 options) {
    return (gOv004_Options.flags & options) != 0;
}
