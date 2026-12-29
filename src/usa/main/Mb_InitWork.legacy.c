#include "../game/download_play.h"
#include <nitro/mi.h>
#include <nitro/os_irq.h>

typedef unsigned short u16;
typedef unsigned int u32;

#define NEW_GROUP_ID 0x10000

extern u16 *gMbInitListCursor;      /* a list that ends with 0 */
extern int gMbStartParentOption;       /* second argument of WMi_StartParentEx */

/* NEW_GROUP_ID requests a fresh temporary group. Return 2 if already initialised. */
int Mb_InitWork(void *memory, MbPlayer *owner, u32 gameGroup, u32 groupId, u32 dma) {
    MbLink *link;
    MbWork *work;
    int irq, i;
    u16 *dest;

    if (gMbWork != 0 && gMbWork->isInitialized != 0) {
        return 2;
    }
    link = (MbLink *)(((u32)memory + 0x1f) & ~0x1f);
    work = (MbWork *)(((u32)link + sizeof(MbLink) + 0x1f) & ~0x1f);
    if (groupId == NEW_GROUP_ID) {
        groupId = WM_GetNextTgid();
    }
    irq = OS_DisableIrq();
    gMbDmaChannel = dma;
    gMbLifeTimeParam1[0] = 0xffff;
    gMbLifeTimeParam3[0] = 5;
    gMbLifeTimeParam2[0] = 40;
    gMbWmLifeTimeLastArg[0] = 40;
    gMbStartParentOption = 1;
    gMbCommWork = link;
    gMbWork = work;
    Fill32(0, link, sizeof(MbLink));
    MIi_CpuClear16(0, work, (int)&((MbWork *)0)->children);
    dest = link->unk530;
    for (i = 0; i < owner->nameLength; i++) {
        *dest++ = owner->name[i];
    }
    dest = &link->unk530[4]; /* a longer name is overwritten from here on if the list has numbers */
    i = 0;
    do {
        if (*gMbInitListCursor == 0) {
            break;
        }
        *dest++ = *gMbInitListCursor++;
        i++;
    } while (i < 16);
    MI_CpuCopyBytes(owner, &work->owner, sizeof(MbPlayer));
    if (owner->nameLength < 10) {
        work->owner.name[owner->nameLength] = 0;
    }
    link->parentPacketSize = 256;
    link->childPacketSize = 8;
    link->sendBufferSize = 0;
    link->receiveBufferSize = 0;
    link->unk52c = 1;
    link->receiveBuffer = work->receiveBuffer;
    link->parameter.openToChildren = 0;
    link->parameter.unk12 = 0;
    link->parameter.unk16 = 1;
    link->parameter.sharesKeys = 0;
    link->parameter.gameGroup = gameGroup;
    link->parameter.groupId = groupId;
    link->parameter.beaconInterval = Mb_GetBeaconIntervalOffset() + 200;
    link->parameter.maxChildren = MB_CHILD_COUNT;
    link->isSending = 0;
    link->isStarted = 0;
    work->isInitialized = 1;
    work->isStartingPackets = 0;
    OS_RestoreIrq(irq);
    return 0;
}
