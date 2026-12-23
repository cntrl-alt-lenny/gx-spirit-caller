#include "ov004_wifi.h"

extern void func_0208fe58(void *dst, int src, unsigned int n);
extern void func_0208fdf0(void *dst, int off, unsigned int len);

void func_ov004_022003d0(UiTask *task, void *arg) {
    func_02092904(data_ov004_02293cb0, 0x800);
    func_0208fe58(data_ov004_02293cb0->oam[0], 0, 0x400);
    func_0208fdf0(data_ov004_02293cb0->oam[1], 0, 0x400);
}
