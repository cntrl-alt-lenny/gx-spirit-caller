#include "ov004_wifi.h"

typedef struct {
    u16 width;
    u16 height;
} BgSize;

extern const BgSize data_ov004_022097e8[];

extern int func_0208de78(void);

void func_ov004_021fedc4(UiCanvas *text) {
    func_ov004_02200840(1, text->task);
    if (text == &data_ov004_02293a24->canvases[0]) {
        func_02094398(0, (void *)func_0208de78(), data_ov004_022097e8[0].width * data_ov004_022097e8[0].height * 32);
    } else {
        func_02094398(0, (void *)func_0208de78(), data_ov004_022097e8[1].width * data_ov004_022097e8[1].height * 32);
    }
    func_ov004_021ff6cc(&text->chars);
}
