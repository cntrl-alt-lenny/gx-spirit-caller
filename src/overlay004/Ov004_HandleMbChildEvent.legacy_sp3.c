#include "game/download_images.h"
#include "game/download_play.h"
#include "ov004_wifi.h"
#include <nitro/os_irq.h>

typedef struct {
    u16 error;
} ErrorInfo;

static inline void AddBitmap(u16 *bitmap, u16 aid) {
    int saved = OS_DisableIrq();
    *bitmap |= 1 << aid;
    OS_RestoreIrq(saved);
}

static inline void CopyMacAddress(const u8 *src, u8 *dst) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
}

static inline void RemoveChild(u16 aid) {
    u16 mask = ~(1 << aid);
    int saved = OS_DisableIrq();
    gOv004_MbWork->status.connected &= mask;
    gOv004_MbWork->status.requesting &= mask;
    gOv004_MbWork->status.accepted &= mask;
    gOv004_MbWork->status.downloading &= mask;
    gOv004_MbWork->status.readyToStart &= mask;
    gOv004_MbWork->status.started &= mask;
    OS_RestoreIrq(saved);
}

/* Parent-side multiboot state callback. Tracks each child's progress in the per-stage bitmaps and
 * drives the parent state. `state` is one of MB_CHILD_.... Mb_NotifyChildEvent passes the child as
 * an int; with an int here the bytes differ. */
void Ov004_HandleMbChildEvent(u16 aid, int state, void *arg) {
    switch (state) {
    case MB_CHILD_PARENT_READY:
        break;

    case MB_CHILD_CONNECTED:
        if (Ov004_GetMbState() != DOWNLOAD_OFFERED) {
            break;
        }
        AddBitmap(&gOv004_MbWork->status.connected, aid);
        CopyMacAddress(((HostNotice *)arg)->peerAddress,
                       gOv004_MbWork->child[aid - 1].address);
        gOv004_MbWork->child[aid - 1].consoleNumber = aid;
        break;

    case MB_CHILD_LEFT:
        if (Ov004_GetMbChildState(aid) != RECEIVER_STARTED) {
            RemoveChild(aid);
        }
        break;

    case MB_CHILD_ASKING: {
        char *user;

        if (Ov004_GetMbState() != DOWNLOAD_OFFERED) {
            Ov004_KickMbChild(aid);
            break;
        }
        gOv004_MbWork->status.requesting |= 1 << aid;
        Ov004_AcceptMbChild(aid);
        user = Mb_GetChildUserInfo(aid);
        if (user != 0) {
            MI_CpuCopyBytes(user, &gOv004_MbWork->child[aid - 1].label, sizeof(PlayerLabel));
        }
        break;
    }

    case MB_CHILD_ACCEPTED:
        break;

    case MB_CHILD_WAITING:
        gOv004_MbWork->status.requesting &= ~(1 << aid);
        gOv004_MbWork->status.accepted |= 1 << aid;
        if (Ov004_GetMbState() == DOWNLOAD_RUNNING) {
            Ov004_StartMbDownload(aid);
        }
        break;

    case MB_CHILD_REFUSED:
        break;

    case MB_CHILD_DOWNLOADING:
        break;

    case MB_CHILD_DOWNLOADED:
        gOv004_MbWork->status.downloading &= ~(1 << aid);
        gOv004_MbWork->status.readyToStart |= 1 << aid;
        break;

    case MB_CHILD_BOOTING:
        break;

    case MB_CHILD_STARTED:
        gOv004_MbWork->status.readyToStart &= ~(1 << aid);
        gOv004_MbWork->status.started |= 1 << aid;
        if (gOv004_MbWork->status.connected == gOv004_MbWork->status.started) {
            Mb_EndParent();
        }
        break;

    case MB_CHILD_GAME_FULL:
        break;

    case MB_CHILD_ENDED:
        if (Ov004_GetMbState() == DOWNLOAD_BOOTING) {
            Ov004_SetMbState(DOWNLOAD_DONE);
        } else {
            Ov004_SetMbState(DOWNLOAD_OFF);
        }
        if (gOv004_MbWork->fileData != 0) {
            gOv004_MbWork->fileData = 0;
        }
        if (gOv004_MbWork->hostMemory != 0) {
            gOv004_MbWork->hostMemory = 0;
        }
        break;

    case MB_CHILD_ERROR:
        switch (((ErrorInfo *)arg)->error) {
        case 8:
            break;
        case 1:
        case 2:
        case 9:
            Ov004_SetMbState(DOWNLOAD_FAILED);
            break;
        }
        break;

    default:
        OS_HaltForever();
        break;
    }
}
