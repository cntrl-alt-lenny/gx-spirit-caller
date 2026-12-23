#include "ov004_wifi.h"

typedef struct {
    u8 index[14];
} IndexTable;

extern const IndexTable data_ov004_022093cc;
extern const UiRect data_ov004_02209460[];
extern const UiRect data_ov004_02209462[];
extern const UiRect data_ov004_02209464[];

void func_ov004_021f05fc(void) {
    IndexTable table = data_ov004_022093cc;
    UiRect rect;
    int index = table.index[data_ov004_02293964];

    if (index >= 3) {
        func_ov004_021e3ad0(3, data_ov004_02209460[index].left, data_ov004_02209464[index].left,
                            data_ov004_02209462[index].left);
        return;
    }
    rect = data_ov004_02209460[index];
    rect.top += 0x1d * data_ov004_0229396c;
    func_ov004_021e3ad0(1, rect.left, rect.right, rect.top);
}
