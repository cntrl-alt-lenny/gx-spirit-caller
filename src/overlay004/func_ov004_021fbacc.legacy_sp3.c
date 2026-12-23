#include "ov004_wifi.h"

extern char data_ov004_0220b2f0[];
extern char data_ov004_0220b320[];

extern int WM_StepDataSharing(WMDataSharingInfo *info, void *data, WMDataSet *set);

int func_ov004_021fbacc(void *out) {
    int result = WM_StepDataSharing(&data_ov004_02293c68->dataSharing, out, &data_ov004_02293c68->dataSet);
    if (result == 7) {
        if (data_ov004_02293c64 != 0) {
            data_ov004_02293c64(0x8000000, data_ov004_0220b2f0);
        }
        return 0;
    }
    if (result == 5) {
        if (data_ov004_02293c64 != 0) {
            data_ov004_02293c64(0x8000000, data_ov004_0220b320);
        }
        func_ov004_021fcc10(result);
        return 0;
    }
    if (result == 0) {
        return 1;
    }
    func_ov004_021fcc10(result);
    return 0;
}
