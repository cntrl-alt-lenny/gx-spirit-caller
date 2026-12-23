#include "ov004_wifi.h"

extern int WM_GetSharedDataAddress(WMDataSharingInfo *info, WMDataSet *set, int aid);

void *func_ov004_021fbb7c(int aid)
{
    return (void *)WM_GetSharedDataAddress(&data_ov004_02293c68->dataSharing, &data_ov004_02293c68->dataSet, aid);
}
