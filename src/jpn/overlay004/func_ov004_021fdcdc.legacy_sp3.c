#include "ov004_wifi.h"

extern const char data_ov004_0220b250[];

extern void func_020907d8(u16 lockId);
extern int func_02097270(Archive *archive);
extern int func_02097434(Archive *archive);
extern void func_02097574(Archive *archive);
extern int func_02097cd0(const char *name);

void func_ov004_021fdcdc(void) {
    func_02097cd0(data_ov004_0220b250);
    func_02097270(&data_ov004_02293a10->archive);
    func_02097434(&data_ov004_02293a10->archive);
    func_02097574(&data_ov004_02293a10->archive);
    func_020907d8(data_ov004_02293a10->lockId);
    data_ov004_02293a10->lockId = 0;
    func_ov004_021ff6cc((void **)data_ov004_02293a10);
    data_ov004_02293a10->tables = 0;
    func_ov004_021ff6cc(&data_ov004_02293a10);
}
