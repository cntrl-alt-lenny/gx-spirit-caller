#include <nitro/mi.h>

extern void CPS_SocRegister(int v);

void func_02041dbc(char *self) {
    MI_CpuFill8(self + 0x1134, 0, 100);
    *(int *)(self + 0x1170) = 0xb68;
    *(int *)(self + 0x1174) = *(int *)(self + 0x19c8);
    *(int *)(self + 0x117c) = 0x5ea;
    *(int *)(self + 0x1180) = *(int *)(self + 0x19cc);
    CPS_SocRegister((int)(self + 0x1134));
}
