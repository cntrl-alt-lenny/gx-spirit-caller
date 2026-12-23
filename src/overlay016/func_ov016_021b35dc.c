/* func_ov016_021b35dc: clear the three OAM/VRAM regions (4K/4K/2K) then release
 * the record's live handle (unk90) if any; return 1. */
#include "ov016_core.h"
#include <nitro/g2.h>
#include <nitro/mi.h>

extern void func_0201ef3c(int a, void *b, void *c);
int func_ov016_021b35dc(void *arg0) {
    char *p = arg0;
    MIi_CpuClearFast(0, G2_GetBG1ScrPtr(), 4096);
    MIi_CpuClearFast(0, G2_GetBG2ScrPtr(), 4096);
    MIi_CpuClearFast(0, G2S_GetBG2ScrPtr(), 2048);
    if (*(int *)(p + 144) != 0) {
        func_0201ef3c(*(int *)(p + 20), p + 28, p + 144);
        *(int *)(p + 148) = 0;
        *(int *)(p + 144) = 0;
    }
    return 1;
}
