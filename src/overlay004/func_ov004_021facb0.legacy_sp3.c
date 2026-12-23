#include "ov004_wifi.h"

ChildInfo *func_ov004_021facb0(int index) {
    ParentWork *work = data_ov004_02293c48;

    if (work->status.connectBmp & (1 << index)) {
        return &work->child[index - 1];
    }
    return 0;
}
