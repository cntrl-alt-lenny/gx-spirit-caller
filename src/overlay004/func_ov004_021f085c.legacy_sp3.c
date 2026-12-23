#include "ov004_wifi.h"

typedef struct {
    u8 index[14];
} IndexTable;

extern const IndexTable data_ov004_0220962c;
extern const UiRect data_ov004_022096c0[];
extern const UiRect data_ov004_022096c2[];
extern const UiRect data_ov004_022096c4[];

void func_ov004_021f085c(void) {
    IndexTable table = data_ov004_0220962c;
    UiRect rect;
    int index = table.index[data_ov004_02293bc4];

    if (index >= 3) {
        func_ov004_021e3ce4(3, data_ov004_022096c0[index].left, data_ov004_022096c4[index].left,
                            data_ov004_022096c2[index].left);
        return;
    }
    rect = data_ov004_022096c0[index];
    rect.top += 0x1d * data_ov004_02293bcc;
    func_ov004_021e3ce4(1, rect.left, rect.right, rect.top);
}
