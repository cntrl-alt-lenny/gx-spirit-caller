#include "../game/ov006_core.h"

extern const u32 data_020fd960[];               /* the script */

int Ov006_ShowPackInfo(PackInfo *info, int show) {
    info->isShown = show;
    if (show != 0) {
        Ov006_InitPackInfoText(info);
        Ov006_DrawInfoPackName(info);
        Ov006_DrawInfoPercent(info);
        Ov006_DrawInfoPackText(info, 0);
        Ov006_ShowPackInfoText(info, 1);
        Ov006_LoadNextPageSign(info);
        if (info->script == 0) {
            info->script = Script_Open(data_020fd960);
            Script_Start(info->script);
            Ov006_SetInfoPack(info, info->pack, 1);
        }
        Script_SetPath(0, (int)info->picturePath);
    } else {
        if (info->script != 0) {
            Script_Close(info->script);
            info->script = 0;
        }
        Ov006_ShowPackInfoText(info, 0);
    }
    return 1;
}
