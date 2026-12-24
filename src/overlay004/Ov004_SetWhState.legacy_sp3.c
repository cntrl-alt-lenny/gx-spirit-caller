#include "ov004_wifi.h"

extern const char *gOv004_WhStateNames[];
extern const char gOv004_WhOldStateFormat[];
extern const char gOv004_WhNewStateFormat[];

void Ov004_SetWhState(int state) {
    if (gOv004_WhTrace != 0) {
        gOv004_WhTrace(RADIO_LOG_BIT, gOv004_WhOldStateFormat,
                       gOv004_WhStateNames[gOv004_WhWork->phase]);
    }
    gOv004_WhWork->phase = state;
    if (gOv004_WhTrace != 0) {
        gOv004_WhTrace(RADIO_LOG_BIT, gOv004_WhNewStateFormat,
                       gOv004_WhStateNames[gOv004_WhWork->phase]);
    }
}
