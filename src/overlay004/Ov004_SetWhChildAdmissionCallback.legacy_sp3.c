#include "ov004_wifi.h"

void Ov004_SetWhChildAdmissionCallback(int (*allowJoin)(HostNotice *notice)) {
    gOv004_WhWork->allowJoin = allowJoin;
}
