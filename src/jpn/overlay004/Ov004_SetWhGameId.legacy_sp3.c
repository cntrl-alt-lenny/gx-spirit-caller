#include "ov004_wifi.h"

void Ov004_SetWhGameId(int value) {
    gOv004_WhWork->host.gameNumber = value;
}
