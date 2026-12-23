#include "ov004_wifi.h"

extern int func_0209f810(WMDataSharingInfo *info, WMDataSet *set, int aid);

void *func_ov004_021fb91c(int aid)
{
    return (void *)func_0209f810(&data_ov004_02293a08->dataSharing, &data_ov004_02293a08->dataSet, aid);
}
