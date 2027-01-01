#include "game/download_play.h"
#include "ov004_wifi.h"
#include "game/mb_player.h"

/* Prepares the host that sends the program, under this console owner's name. Ov004_StartMb starts
 * it later. */
void Ov004_InitMb(u32 gameGroup, u32 groupId) {
    MbPlayer label;
    OwnerInfo owner;

    OS_GetOwnerInfo(&owner);
    label.colour = owner.colour;
    label.nameLength = owner.nicknameLength;
    MI_CpuCopyBytes(owner.nickname, label.name, owner.nicknameLength << 1);
    label.number = 0;
    {
        DownloadProgress status = {0};
        gOv004_MbWork->status = status;
    }
    gOv004_MbWork->hostMemory = gOv004_MbWork->hostStorage;
    if (Mb_InitWork(gOv004_MbWork->hostMemory, &label, gameGroup, groupId, 2)) {
        OS_HaltForever();
    }
    Mb_SetTransferSizes(0x100, 1);
    /* the handler takes the child as u16 */
    Mb_SetChildEventCallback((MbChildEventCallback)Ov004_HandleMbChildEvent);
    Ov004_SetMbState(DOWNLOAD_READY);
}
