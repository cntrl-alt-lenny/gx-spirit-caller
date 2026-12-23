#include "ov004_wifi.h"

extern int func_0209f904(WMDataSharingInfo *info, WMDataSet *set, int aid);

void *func_ov004_021fbb7c(int aid)
{
    return (void *)func_0209f904(&data_ov004_02293c68->dataSharing, &data_ov004_02293c68->dataSet, aid);
}
