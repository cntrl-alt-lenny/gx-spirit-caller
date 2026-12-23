#include "ov004_wifi.h"

extern void OS_GetOwnerInfo(u8 *out);
extern void func_020a1d48(void *callback);
extern int func_020a3d40(int arg0, int arg1);
extern int func_020a3e54(void *work, ConsoleInfo *user, u32 arg2, u32 arg3, u32 arg4);

void func_ov004_021fb530(u32 arg0, u32 arg1) {
    ConsoleInfo info;
    OwnerInfo owner;

    OS_GetOwnerInfo((u8 *)&owner);
    info.favoriteColor = owner.favoriteColor;
    info.nameLength = owner.nickNameLength;
    func_02094688(owner.nickName, info.name, owner.nickNameLength << 1);
    info.playerNo = 0;
    {
        ParentStatus status = {0};
        data_ov004_022939e8->status = status;
    }
    data_ov004_022939e8->commWorkPtr = data_ov004_022939e8->commWork;
    if (func_020a3e54(data_ov004_022939e8->commWorkPtr, &info, arg0, arg1, 2)) {
        func_02093b08();
    }
    func_020a3d40(0x100, 1);
    func_020a1d48(func_ov004_021fabd4);
    func_ov004_021fabc0(1);
}
