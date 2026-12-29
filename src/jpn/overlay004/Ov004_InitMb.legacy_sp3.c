#include "ov004_wifi.h"
#include "game/mb_player.h"

/* As in game/download_play.h, which does not fit with ov004_wifi.h. */
typedef void (*MbChildEventCallback)(int child, int state, void *data);

extern void OS_GetOwnerInfo(struct OwnerInfo *out);
extern void Mb_SetChildEventCallback(MbChildEventCallback callback);
extern int Mb_SetTransferSizes(int parentPacketSize, int maxChildren);
extern int Mb_InitWork(void *memory, MbPlayer *owner, u32 gameGroup, u32 groupId, u32 dma);

/* Prepares the host that sends the program, under this console owner's name. Ov004_StartMb starts
 * it later. */
void Ov004_InitMb(u32 gameGroup, u32 groupId) {
    MbPlayer label;
    ConsoleOwner owner;

    OS_GetOwnerInfo(&owner);
    label.colour = owner.colour;
    label.nameLength = owner.nameChars;
    MI_CpuCopyBytes(owner.displayName, label.name, owner.nameChars << 1);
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
    Ov004_SetMbState(1);
}
