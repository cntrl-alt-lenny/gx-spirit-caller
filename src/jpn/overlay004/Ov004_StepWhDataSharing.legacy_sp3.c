#include "ov004_wifi.h"

extern char gOv004_WhNoChildText[];
extern char gOv004_WhNoDataSetText[];

extern int WM_StepDataSharing(WmDataSharing *info, void *out, WmSharedSet *block);

int Ov004_StepWhDataSharing(void *out) {
    int result = WM_StepDataSharing(&gOv004_WhWork->packets, out, &gOv004_WhWork->latest);
    if (result == 7) {
        if (gOv004_WhTrace != 0) {
            gOv004_WhTrace(RADIO_LOG_BIT, gOv004_WhNoChildText);
        }
        return 0;
    }
    if (result == 5) {
        if (gOv004_WhTrace != 0) {
            gOv004_WhTrace(RADIO_LOG_BIT, gOv004_WhNoDataSetText);
        }
        Ov004_SetWhError(result);
        return 0;
    }
    if (result == 0) {
        return 1;
    }
    Ov004_SetWhError(result);
    return 0;
}
