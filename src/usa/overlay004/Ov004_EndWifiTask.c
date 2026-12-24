#include "ov004_wifi_task.h"

void Ov004_EndWifiTask(void) {
    if (func_02032638() != 0) {
        func_02032fc8(func_02032638(), 0);
        func_02032f74(func_02032638(), 0);
        func_02032f90(func_02032638(), 0);
    }
    Ov004_SetWifiTask(0);
}
