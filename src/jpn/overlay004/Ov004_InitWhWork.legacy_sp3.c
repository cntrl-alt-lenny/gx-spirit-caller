#include "ov004_wifi.h"

void Ov004_InitWhWork(RadioSession *obj) {
    gOv004_WhWork = obj;
    obj->phase = 0;
    gOv004_WhWork->unk13a8 = 0;
    gOv004_WhWork->prepareKey = 0;
    gOv004_WhWork->unk13b0 = 0;
}
