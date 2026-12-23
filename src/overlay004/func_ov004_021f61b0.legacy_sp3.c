#include "ov004_wifi.h"

typedef struct {
    int id[3];
} MessageTable;

extern MessageTable data_ov004_02209874;

void func_ov004_021f61b0(void) {
    MessageTable table = data_ov004_02209874;
    int choice;

    if (func_ov004_021fed24(1) != 0) {
        return;
    }
    if (func_ov004_021fed24(0) != 0) {
        return;
    }
    func_ov004_021e78e0(0, &choice);
    func_ov004_021fa898(table.id[choice], 1, 1, -1, 0);
    func_ov004_021e7958(func_ov004_021f6168);
}
