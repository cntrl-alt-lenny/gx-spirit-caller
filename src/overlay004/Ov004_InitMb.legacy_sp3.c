#include "ov004_wifi.h"

extern void OS_GetOwnerInfo(u8 *out);
extern void func_020a1e3c(void *callback);
extern int func_020a3e34(int arg0, int arg1);
extern int func_020a3f48(void *work, PlayerLabel *input, u32 arg2, u32 arg3, u32 arg4);

void Ov004_InitMb(u32 arg0, u32 arg1) {
    PlayerLabel info;
    ConsoleOwner owner;

    OS_GetOwnerInfo((u8 *)&owner);
    info.colour = owner.colour;
    info.nameChars = owner.nameChars;
    func_02094688(owner.displayName, info.displayName, owner.nameChars << 1);
    info.consoleNumber = 0;
    {
        DownloadProgress status = {0};
        gOv004_MbWork->status = status;
    }
    gOv004_MbWork->hostMemory = gOv004_MbWork->hostStorage;
    if (func_020a3f48(gOv004_MbWork->hostMemory, &info, arg0, arg1, 2)) {
        func_02093bfc();
    }
    func_020a3e34(0x100, 1);
    func_020a1e3c(Ov004_HandleMbChildEvent);
    Ov004_SetMbState(1);
}
