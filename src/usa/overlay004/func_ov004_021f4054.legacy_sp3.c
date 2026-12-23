#include "ov004_wifi.h"

typedef struct {
    u8 v[4];
} Table;

extern const Table data_ov004_02209494;
extern const Table data_ov004_02209498;

void func_ov004_021f4054(void)
{
    Table a = data_ov004_02209494;
    Table b = data_ov004_02209498;
    int n;

    if (data_ov004_02293990 > 3) {
        return;
    }
    func_ov004_021f6f18(data_ov004_02293994->background, a.v[data_ov004_02293990], a.v[data_ov004_02293990]);
    if (data_ov004_02293990 == 3) {
        return;
    }
    n = func_ov004_021f8448(data_ov004_02293990);
    if (n > 2) {
        n = 3;
    }
    func_ov004_021fe0d0(data_ov004_02293994->slots[data_ov004_02293990], -1, 0, b.v[n]);
}
