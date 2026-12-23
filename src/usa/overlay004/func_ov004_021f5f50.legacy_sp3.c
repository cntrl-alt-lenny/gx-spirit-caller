#include "ov004_wifi.h"

typedef struct {
    int id[3];
} MessageTable;

extern MessageTable data_ov004_02209614;

void func_ov004_021f5f50(void) {
    MessageTable table = data_ov004_02209614;
    int choice;

    if (func_ov004_021feac4(1) != 0) {
        return;
    }
    if (func_ov004_021feac4(0) != 0) {
        return;
    }
    func_ov004_021e76cc(0, &choice);
    func_ov004_021fa638(table.id[choice], 1, 1, -1, 0);
    func_ov004_021e7744(func_ov004_021f5f08);
}
