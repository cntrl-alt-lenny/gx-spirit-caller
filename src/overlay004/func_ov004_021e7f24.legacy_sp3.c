#include "ov004_wifi.h"

typedef struct {
    char pad_00[8];
    void *unk_08;
} Obj021e7f24;

void func_ov004_021e7f24(Obj021e7f24 *obj) {
    func_ov004_021fdd38(obj->unk_08);
    func_ov004_021fe96c(data_ov004_02293b50->pool, obj);
}
