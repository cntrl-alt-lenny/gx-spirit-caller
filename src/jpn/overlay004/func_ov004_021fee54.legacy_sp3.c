#include "ov004_wifi.h"

typedef struct {
    u16 width;
    u16 height;
} BgSize;

extern const u16 data_ov004_022097e4[];
extern const BgSize data_ov004_022097e8[];

extern void func_0208f8a0(void *a, int b, u32 c);
extern void func_0208f838(void *a, int b, u32 c);

void func_ov004_021fee54(UiTask *task, void *arg)
{
    u8 *flag = arg;
    int size;

    if (*flag == 0) {
        return;
    }
    if (flag == &data_ov004_02293a24->dirty[0]) {
        size = (data_ov004_022097e8[0].width * data_ov004_022097e8[0].height) << 5;
        DC_FlushRange(data_ov004_02293a24->canvases[0].chars, size);
        func_0208f8a0(data_ov004_02293a24->canvases[0].chars, data_ov004_022097e4[0] << 5, size);
    } else {
        size = (data_ov004_022097e8[1].width * data_ov004_022097e8[1].height) << 5;
        DC_FlushRange(data_ov004_02293a24->canvases[1].chars, size);
        func_0208f838(data_ov004_02293a24->canvases[1].chars, data_ov004_022097e4[1] << 5, size);
    }
    *flag = 0;
}
