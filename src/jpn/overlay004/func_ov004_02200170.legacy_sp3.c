#include "ov004_wifi.h"

extern void func_0208fd70(void *dst, int src, unsigned int n);
extern void func_0208fd08(void *dst, int off, unsigned int len);

void func_ov004_02200170(UiTask *task, void *arg) {
    func_0209281c(data_ov004_02293a50, 0x800);
    func_0208fd70(data_ov004_02293a50->oam[0], 0, 0x400);
    func_0208fd08(data_ov004_02293a50->oam[1], 0, 0x400);
}
