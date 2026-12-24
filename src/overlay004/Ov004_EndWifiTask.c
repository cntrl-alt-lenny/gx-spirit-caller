#include "ov004_wifi_task.h"

void Ov004_EndWifiTask(void) {
    if (func_0203268c() != 0) {
        func_0203301c(func_0203268c(), 0);
        func_02032fc8(func_0203268c(), 0);
        func_02032fe4(func_0203268c(), 0);
    }
    Ov004_SetWifiTask(0);
}
