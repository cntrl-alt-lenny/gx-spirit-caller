#include <nitro/os_lock.h>

typedef struct {
    short field0;
    short field2;
} Data_021a9938;

extern Data_021a9938 data_021a9938;
extern void CpuSet(const void *src, void *dst, unsigned int lenMode);

void func_020a60fc(void) {
    int zero = 0;

    CpuSet(&zero, &data_021a9938, 0x05000001);
    data_021a9938.field2 = (short)OS_GetLockID();
}
