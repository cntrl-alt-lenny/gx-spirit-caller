#include "ov004_wifi.h"

extern void OS_GetOwnerInfo(u8 *out);
extern void func_020a1e3c(void *callback);
extern int func_020a3e34(int arg0, int arg1);
extern int func_020a3f48(void *work, ConsoleInfo *user, u32 arg2, u32 arg3, u32 arg4);

void func_ov004_021fb790(u32 arg0, u32 arg1) {
    ConsoleInfo info;
    OwnerInfo owner;

    OS_GetOwnerInfo((u8 *)&owner);
    info.favoriteColor = owner.favoriteColor;
    info.nameLength = owner.nickNameLength;
    func_02094688(owner.nickName, info.name, owner.nickNameLength << 1);
    info.playerNo = 0;
    {
        ParentStatus status = {0};
        data_ov004_02293c48->status = status;
    }
    data_ov004_02293c48->commWorkPtr = data_ov004_02293c48->commWork;
    if (func_020a3f48(data_ov004_02293c48->commWorkPtr, &info, arg0, arg1, 2)) {
        func_02093bfc();
    }
    func_020a3e34(0x100, 1);
    func_020a1e3c(func_ov004_021fae34);
    func_ov004_021fae20(1);
}
