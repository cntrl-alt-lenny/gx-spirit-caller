#include "ov004_wifi.h"

#define AOSS_NAME_LENGTH 12     /* "NINTENDO-DS" and the 0 */

extern const u8 gOv004_AossUserName[];

/* Reads this console's MAC address. */
extern void OS_GetMacAddress(u8 *dst);
extern int Ov004_StartAossDriver(void *(*alloc)(u32), void (*release)(void *ptr));

void Ov004_StartAoss(void) {
    AossUser user;

    gOv004_Aoss = Ov004_AllocCleared(sizeof(AossParams), 4);
    gOv004_AossDone = FALSE;
    MIi_CpuClear16(0, &user, sizeof(user));
    user.kind = 0x50;
    user.nameLength = AOSS_NAME_LENGTH;
    MI_CpuCopyBytes(gOv004_AossUserName, user.name, AOSS_NAME_LENGTH);
    gOv004_Aoss->security = 3;
    gOv004_Aoss->user = user;
    gOv004_Aoss->scanCount = 1;
    gOv004_Aoss->scanInterval = -1;
    gOv004_Aoss->retryCount = 1;
    gOv004_Aoss->retryInterval = -1;
    gOv004_Aoss->timeout = -1;
    OS_GetMacAddress(gOv004_Aoss->mac);
    if (Ov004_StartAossDriver(Ov004_AllocAossMemory, Ov004_FreeAossMemory) != 0) {
        OS_HaltForever();
    }
}
