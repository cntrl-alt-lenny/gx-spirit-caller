#include "game/ov019_core.h"

int Ov019_FreePortraits(DuelistInfo *info) {
    func_020058b4();
    if (info->portrait.files[0] != 0) {
        func_0201ef3c(info->portrait.animationBank, info->portrait.sprites, info->portrait.files);
        info->portrait.files[1] = 0;
        info->portrait.files[0] = 0;
    }
    if (gOv019_PortraitPalettes[0] != 0) {
        Task_InvokeLocked(gOv019_PortraitPalettes[0]);
    }
    if (info->spirit.files[0] != 0) {
        func_0201ef3c(info->spirit.animationBank, info->spirit.sprites, info->spirit.files);
        info->spirit.files[1] = 0;
        info->spirit.files[0] = 0;
    }
    if (gOv019_PortraitPalettes[1] != 0) {
        Task_InvokeLocked(gOv019_PortraitPalettes[1]);
    }
    return 1;
}
