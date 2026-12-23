#include "ov004_wifi.h"

ChildInfo *func_ov004_021faa50(int index) {
    ParentWork *work = data_ov004_022939e8;

    if (work->status.connectBmp & (1 << index)) {
        return &work->child[index - 1];
    }
    return 0;
}
