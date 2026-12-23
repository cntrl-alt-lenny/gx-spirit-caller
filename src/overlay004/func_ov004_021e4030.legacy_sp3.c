#include "ov004_wifi.h"

typedef struct {
        UiOam *oam;
    UiTask *task;
} Ov004Obj_02293b18;

extern Ov004Obj_02293b18 *data_ov004_02293b18;

void func_ov004_021e4030(void)
{
    if (data_ov004_02293b18 == 0) {
        return;
    }
    func_ov004_02200aa0(0, data_ov004_02293b18->task);
    func_ov004_02200310(data_ov004_02293b18->oam);
    func_ov004_021ff92c(&data_ov004_02293b18);
}
