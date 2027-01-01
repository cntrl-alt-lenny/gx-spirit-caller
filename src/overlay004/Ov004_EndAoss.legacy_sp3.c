#include "game/ov004_wifi_scene.h"
#include "ov004_wifi.h"

/* Ends AOSS; on request it takes over the settings, if there are any. */
void Ov004_EndAoss(int save) {
    Ov004_EndAossDriver();
    if (save && gOv004_Aoss->result == AOSS_RESULT_OK && gOv004_AossDone == TRUE) {
        Ov004_SaveAossProfile(&gOv004_Aoss->settings);
    }
    Ov004_FreeAndClear(&gOv004_Aoss);
}
