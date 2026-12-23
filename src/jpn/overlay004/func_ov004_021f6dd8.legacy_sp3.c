#include "ov004_wifi.h"

extern unsigned char data_ov004_022939b8;
extern void func_020938b0(unsigned char *out);

void func_ov004_021f6dd8(void) {
    unsigned short name[11];
    OwnerInfo info;

    data_ov004_022939b8 = 0;
    func_ov004_021f6d14();
    func_ov004_021e3c54(8);
    func_ov004_021e38ac(2);
    func_020938b0((unsigned char *)&info);
    func_02094398(0, name, sizeof(name));
    func_020943b0(info.nickName, name, info.nickNameLength << 1);
    func_ov004_021e3730(name, 0x28);
    func_ov004_021e2e1c(0);
    func_ov004_021f9c30(func_ov004_021f68f4);
    func_ov004_021f8988(0xb);
    func_ov004_021e7744(func_ov004_021f6cd8);
}
