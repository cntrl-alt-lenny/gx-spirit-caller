#include "ov004_wifi.h"

extern int WM_GetSharedDataAddress(WMDataSharingInfo *info, WMDataSet *set, int aid);

void *func_ov004_021fb91c(int aid)
{
    return (void *)WM_GetSharedDataAddress(&data_ov004_02293a08->dataSharing, &data_ov004_02293a08->dataSet, aid);
}
