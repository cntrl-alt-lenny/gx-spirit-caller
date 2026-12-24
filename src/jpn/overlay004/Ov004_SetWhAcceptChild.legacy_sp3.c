#include "ov004_wifi.h"

void Ov004_SetWhAcceptChild(int (*value)(HostNotice *notice)) {
    gOv004_WhWork->allowJoin = value;
}
