/* func_ov002_02221f50: send event (d008c+3308, (u16)*arg0, 1, 0); return 0. */
#include "ov002_core.h"
extern void Ov002_AddPlayerEffect(int a, int b, int c, int d);
int func_ov002_02221f50(void *arg0) {
    Ov002_AddPlayerEffect(*(int *)(data_ov002_022d008c + 3308), *(u16 *)arg0, 1, 0);
    return 0;
}
