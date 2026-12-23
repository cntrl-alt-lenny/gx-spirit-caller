#include "ov004_wifi.h"

typedef struct Entry {
    char unk_00[0x4];
    void *pool;
    char unk_08[0x38];
} Entry;

extern Entry *data_ov004_02293cec;

void func_ov004_02200aac(int list, void *task) {
    func_ov004_021fe96c(data_ov004_02293cec[list].pool, task);
}
