#include "ov004_wifi.h"
#include <nitro/g2.h>

typedef struct {
    u16 width;
    u16 height;
} BgSize;

extern const BgSize data_ov004_02209a48[];

void func_ov004_021ff024(UiCanvas *text) {
    func_ov004_02200aa0(1, text->task);
    if (text == &data_ov004_02293c84->canvases[0]) {
        MIi_CpuClear16(0, (void *)G2_GetBG0CharPtr(), data_ov004_02209a48[0].width * data_ov004_02209a48[0].height * 32);
    } else {
        MIi_CpuClear16(0, (void *)G2_GetBG0CharPtr(), data_ov004_02209a48[1].width * data_ov004_02209a48[1].height * 32);
    }
    func_ov004_021ff92c(&text->chars);
}
