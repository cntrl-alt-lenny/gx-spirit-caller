#include "../game/ov006_core.h"

extern const u32 gOv006_CardInfoScript[];               /* the script */
#define FILE_CARD_PICTURE 41                    /* of the files for the scripts */

int Ov006_ShowCardInfo(CardInfo *info, int show) {
    info->isShown = show;
    info->viewChanged = 1;
    if (info->isShown != 0) {
        REG_BG2CNT = REG_BG2CNT & ~BGCNT_PRIORITY;
        REG_BG2CNT = (REG_BG2CNT & BGCNT_KEEP) | BG_TILES(0) | BG_MAP(14);
        REG_BG3CNT = REG_BG3CNT & ~BGCNT_PRIORITY;
        REG_BG3CNT = (REG_BG3CNT & BGCNT_KEEP) | BG_TILES(0) | BG_MAP(15);
        if (info->script == 0) {
            info->script = Script_Open(gOv006_CardInfoScript);
            Script_Start(info->script);
            Ov006_SetInfoCard(info, info->card, 1);
        }
        Script_SetPath(FILE_CARD_PICTURE, info->picturePath);
        CardText_Init(2, 3);
    } else if (info->script != 0) {
        Script_Close(info->script);
        info->script = 0;
    }
    CardText_SetVisible(info->isShown);
    return 1;
}
