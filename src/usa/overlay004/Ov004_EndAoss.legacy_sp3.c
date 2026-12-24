#include "ov004_wifi.h"

extern int Ov004_EndAossDriver(void);

/* Ends AOSS; on request it takes over the settings, if there are any. */
void Ov004_EndAoss(int save) {
    Ov004_EndAossDriver();
    if (save && gOv004_Aoss->result == 0 && gOv004_AossDone == TRUE) {
        Ov004_SaveAossProfile(&gOv004_Aoss->settings);
    }
    Ov004_FreeAndClear(&gOv004_Aoss);
}
