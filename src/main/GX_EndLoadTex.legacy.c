#include <nitro/gx.h>
#include <nitro/mi.h>

extern int data_0210249c;
extern int data_021a6348, data_021a6350, data_021a634c, data_021a633c;
void GX_EndLoadTex(void) {
    if (data_0210249c != -1) MI_WaitDma(data_0210249c);
    GX_SetBankForTex(data_021a6348);
    data_021a6350 = 0;
    data_021a634c = 0;
    data_021a633c = 0;
    data_021a6348 = 0;
}
