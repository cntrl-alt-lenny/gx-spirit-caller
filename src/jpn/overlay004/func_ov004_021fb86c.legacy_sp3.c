#include "ov004_wifi.h"

extern char data_ov004_0220b090[];
extern char data_ov004_0220b0c0[];

extern int WM_StepDataSharing(WMDataSharingInfo *info, void *data, WMDataSet *set);

int func_ov004_021fb86c(void *out) {
    int result = WM_StepDataSharing(&data_ov004_02293a08->dataSharing, out, &data_ov004_02293a08->dataSet);
    if (result == 7) {
        if (data_ov004_02293a04 != 0) {
            data_ov004_02293a04(0x8000000, data_ov004_0220b090);
        }
        return 0;
    }
    if (result == 5) {
        if (data_ov004_02293a04 != 0) {
            data_ov004_02293a04(0x8000000, data_ov004_0220b0c0);
        }
        func_ov004_021fc9b0(result);
        return 0;
    }
    if (result == 0) {
        return 1;
    }
    func_ov004_021fc9b0(result);
    return 0;
}
