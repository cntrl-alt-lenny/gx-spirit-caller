#include "ov004_wifi.h"

typedef struct {
    u8 v[4];
} Table;

extern const Table data_ov004_022096f4;
extern const Table data_ov004_022096f8;

void func_ov004_021f42b4(void)
{
    Table a = data_ov004_022096f4;
    Table b = data_ov004_022096f8;
    int n;

    if (data_ov004_02293bf0 > 3) {
        return;
    }
    func_ov004_021f7178(data_ov004_02293bf4->background, a.v[data_ov004_02293bf0], a.v[data_ov004_02293bf0]);
    if (data_ov004_02293bf0 == 3) {
        return;
    }
    n = func_ov004_021f86a8(data_ov004_02293bf0);
    if (n > 2) {
        n = 3;
    }
    func_ov004_021fe330(data_ov004_02293bf4->slots[data_ov004_02293bf0], -1, 0, b.v[n]);
}
