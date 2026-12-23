#include "ov004_wifi.h"

extern unsigned char data_ov004_02293c18;
extern void OS_GetOwnerInfo(unsigned char *out);

void func_ov004_021f7038(void) {
    unsigned short name[11];
    OwnerInfo info;

    data_ov004_02293c18 = 0;
    func_ov004_021f6f74();
    func_ov004_021e3e68(8);
    func_ov004_021e3ac0(2);
    OS_GetOwnerInfo((unsigned char *)&info);
    MIi_CpuClear16(0, name, sizeof(name));
    MIi_CpuCopy16(info.nickName, name, info.nickNameLength << 1);
    func_ov004_021e3944(name, 0x28);
    func_ov004_021e3030(0);
    func_ov004_021f9e90(func_ov004_021f6b54);
    func_ov004_021f8be8(0xb);
    func_ov004_021e7958(func_ov004_021f6f38);
}
