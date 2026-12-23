#include <nitro/gx.h>
#include <nitro/mi.h>

extern int data_021023bc;
extern int data_021a6268, data_021a6270, data_021a626c, data_021a625c;
void GX_EndLoadTex(void) {
    if (data_021023bc != -1) MI_WaitDma(data_021023bc);
    GX_SetBankForTex(data_021a6268);
    data_021a6270 = 0;
    data_021a626c = 0;
    data_021a625c = 0;
    data_021a6268 = 0;
}
