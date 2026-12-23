#include "ov004_wifi.h"

extern const char data_ov004_0220b4b0[];

extern void func_020908c0(u16 lockId);
extern int func_02097364(Archive *archive);
extern int func_02097528(Archive *archive);
extern void func_02097668(Archive *archive);
extern int func_02097dc4(const char *name);

void func_ov004_021fdf3c(void) {
    func_02097dc4(data_ov004_0220b4b0);
    func_02097364(&data_ov004_02293c70->archive);
    func_02097528(&data_ov004_02293c70->archive);
    func_02097668(&data_ov004_02293c70->archive);
    func_020908c0(data_ov004_02293c70->lockId);
    data_ov004_02293c70->lockId = 0;
    func_ov004_021ff92c((void **)data_ov004_02293c70);
    data_ov004_02293c70->tables = 0;
    func_ov004_021ff92c(&data_ov004_02293c70);
}
