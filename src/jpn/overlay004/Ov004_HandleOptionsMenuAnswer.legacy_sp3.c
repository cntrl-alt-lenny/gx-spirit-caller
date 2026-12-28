#include "ov004_wifi.h"

extern u8 gOv004_OptionsMenuChoice;
extern u8 gOv004_OptionsMenuChosen;
struct DwcConsoleId;
extern void DWCi_BM_GetWiFiInfo(struct DwcConsoleId *rec);

void Ov004_HandleOptionsMenuAnswer(void) {
    ConsoleIdentity rec;

    switch (Ov004_GetBarResult()) {
    case 0:
        Ov004_PlaySound(UI_SOUND_BACK);
        break;
    case 1:
        DWCi_BM_GetWiFiInfo(&rec);
        if (gOv004_OptionsMenuChoice != 0 && rec.userId == 0) {
            Ov004_PlaySound(UI_SOUND_REFUSED);
            Ov004_SetBarResult(-1);
            return;
        }
        Ov004_PlaySound(UI_SOUND_DECIDE);
        Ov004_LightOptionsMenuChoice();
        gOv004_OptionsMenuChosen = 1;
        break;
    default:
        return;
    }
    Ov004_SetScreen(Ov004_CloseOptionsMenu);
}
