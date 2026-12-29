#include "../game/ov004_setup_state.h"
#include "ov004_wifi.h"

extern void OS_GetOwnerInfo(struct OwnerInfo *out);

void Ov004_OpenUsbGrant(void) {
    u16 name[11];
    ConsoleOwner owner;

    gOv004_UsbGrantResult = 0;
    Ov004_LoadUsbGrant();
    Ov004_ShowTitle(UI_TITLE_USB);
    Ov004_EnterStep(UI_STEP_3);
    OS_GetOwnerInfo(&owner);
    MIi_CpuClear16(0, name, sizeof(name));
    MIi_CpuCopy16(owner.displayName, name, owner.nameChars << 1);
    Ov004_ShowMessageWithName(name, MSG_USB_GRANT);
    Ov004_ShowWaitIcon(0);
    Ov004_StartUsbSearch(Ov004_HandleUsbGrantEvent);
    Ov004_PlaySound(UI_SOUND_WAIT);
    Ov004_SetScreen(Ov004_FadeInUsbGrant);
}
