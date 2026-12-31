/* Data over the wireless helper (Wh_GetErrorName.c): a list of the parents found,
 * a queue of packets to send and a queue of received data.
 *
 * One original file: its variables are all reached through the first of them,
 * gWirelessReceiveTail, which only happens when the file defines them. That is also
 * where 0x021900dc comes from: it is gWirelessReceiveTail + 0x300, on the way to
 * gWirelessReceivedData. The packet being sent has a 32-byte aligned section of its
 * own after them, which dsd cannot list as a second range of this file. */
#include <nitro/os_thread.h>
#include <nitro/mi.h>
#include <nitro/os_sync.h>
#include <runtime/string.h>
#include "game/wireless.h"

#define PARENT_MAX 32
#define QUEUE_LENGTH 32
#define PACKET_SIZE 16     /* two bytes of header, then the data */
#define PARENT_TIMEOUT 150 /* frames until a parent is forgotten */
#define REG_IME (*(volatile u16 *)0x04000208)

/* The high byte of the header. Longer data has all its packets but the last on CHANNEL_PART. */
#define CHANNEL_PART 255

/* sMode: what Wireless_Update works towards. */
enum { MODE_STOP, MODE_SHUTDOWN, MODE_RESET, MODE_SEARCH, MODE_PARENT, MODE_CHILD };

/* sState: as in ov004_core.h. */
enum { WIRELESS_OFF, WIRELESS_IDLE, WIRELESS_LOOKING = 3, WIRELESS_WAITING, WIRELESS_JOINED };

#include "game/wireless_parent.h"

typedef struct {
    u16 data[PACKET_SIZE / 2];
} Packet;

extern const u16 gWirelessBroadcastMac[];

extern void VBlank_SetWirelessCallback(void (*callback)(void));
extern BOOL Wh_StartScan(void (*callback)(ParentInfo *), const u16 *mac, u16 channel);
extern int Wh_StopScan(void);
extern void Wh_SetGameGroup(u32 gameGroup);
extern void Wh_SetLog(void (*callback)(const char *format, ...));
extern u16 Wh_GetPresentPlayers(void);
extern int Wh_GetState(void);
extern int Wh_GetRole(void);
extern void Wh_ParentStub(ParentInfo *parent);
extern int Wh_MeasureChannels(void);
extern u16 Wh_ChooseChannel(void);
extern BOOL Wh_Init(void);
extern BOOL Wh_StartAsParent(int mode, u16 sessionId, u16 channel);
extern int Wh_StartAsChild(int mode, const ParentInfo *parent);
extern void Wh_SetReceiver(void (*callback)(u16 aid, void *data, u16 size));
extern BOOL Wh_SendData(const void *data, int size, void (*done)(BOOL ok));
extern void Wh_Reset(void);
extern void WH_Finalize(void);
extern int Wh_End(void);
extern void Os_WaitForVBlank(void);
extern void MI_CpuCopyBytes(const void *src, void *dst, u32 size);
extern u16 WM_GetNextTgid(void);
extern int WM_GetLinkLevel(void);
#include "../game/wireless_library.h"

extern u8 gWirelessSendPacket[PACKET_SIZE] __attribute__((aligned(32))); /* the packet being sent */
extern int gWirelessSendIdle;                                            /* nothing is being sent */

ParentInfo gWirelessParents[PARENT_MAX] = {0};
u16 gWirelessReceivedData[0x200] = {0}; /* received data */
Packet gWirelessSendQueue[QUEUE_LENGTH] = {0};
int gWirelessParentTimers[PARENT_MAX] = {0};   /* frames until each parent is forgotten */
u16 gWirelessReceiveSizes[QUEUE_LENGTH] = {0}; /* sizes of the received entries */
u16 gWirelessSendSizes[QUEUE_LENGTH] = {0};    /* sizes of the packets to send */
OSMutex gWirelessReceiveMutex = {0};           /* of the queue of received data */
OSMutex gWirelessSendQueueMutex = {0};         /* of the queue of packets to send */
static int sMode = 0;
static u32 sSendHead = 0;
static int sState = 0;
static int sTimer = 0; /* no timer: what the two consoles do, LINK_ in ov004_core.h */
static int sParentIndex = 0;
static u32 sSendCount = 0;
static u32 sReceiveHead = 0;
u32 gWirelessReceiveTail = 0; /* end of the queue of received data */

static inline u16 DisableIme(void) {
    u16 previous = REG_IME;
    REG_IME = 0;
    return previous;
}

static inline u16 RestoreIme(u16 value) {
    u16 previous = REG_IME;
    REG_IME = value;
    return previous;
}

BOOL Wireless_IsConnected(void);
BOOL Wireless_IsParent(void);
int Wireless_GetChildCount(void);
void Wireless_StartSearch(void);

void Wireless_OnSent(BOOL ok) {
    gWirelessSendIdle = 1;
}

void Wireless_OnIndication(union WmEvent *event) {}

void Wireless_AddParent(ParentInfo *parent) {
    int i;
    int firstEmpty = -1;

    for (i = 0; i < PARENT_MAX; i++) {
        if (gWirelessParentTimers[i] == 0) {
            if (firstEmpty < 0) {
                firstEmpty = i;
            }
        } else if (memcmp(gWirelessParents[i].scanKey, parent->scanKey, sizeof(parent->scanKey)) ==
                   0) {
            gWirelessParents[i] = *parent;
            gWirelessParentTimers[i] = PARENT_TIMEOUT;
            return;
        }
    }
    if (firstEmpty < 0) {
        return;
    }
    Wh_ParentStub(parent);
    gWirelessParents[firstEmpty] = *parent;
    gWirelessParentTimers[firstEmpty] = PARENT_TIMEOUT;
}

void Wireless_ClearReceived(void) {
    sReceiveHead = 0;
    gWirelessReceiveTail = 0;
    MI_CpuFill8(gWirelessReceiveSizes, 0, sizeof(gWirelessReceiveSizes));
}

/* Adds received data to the queue, or to its last entry. */
void Wireless_QueueReceived(u16 *src, int size, BOOL append) {
    char *dst;
    u32 i, end;

    OS_LockMutex(&gWirelessReceiveMutex);
    i = sReceiveHead;
    dst = (char *)gWirelessReceivedData;
    end = gWirelessReceiveTail;
    while (i != end) {
        dst += gWirelessReceiveSizes[i];
        i = (i + 1) & (QUEUE_LENGTH - 1);
    }
    if (append) {
        MIi_CpuCopy16(src + 1, dst + (gWirelessReceiveSizes[end] + 2), size - 2);
        gWirelessReceiveSizes[gWirelessReceiveTail] += size - 2;
    } else {
        if (gWirelessReceiveSizes[end]) {
            MIi_CpuCopy16(src + 1, dst + (gWirelessReceiveSizes[end] + 2), size - 2);
            *(u16 *)dst = *src;
        } else {
            MIi_CpuCopy16(src, dst, size);
        }
        gWirelessReceiveSizes[gWirelessReceiveTail] += size;
        gWirelessReceiveTail = (gWirelessReceiveTail + 1) & (QUEUE_LENGTH - 1);
    }
    OS_UnlockMutex(&gWirelessReceiveMutex);
}

/* Takes the first entry out of the queue if it is for this channel. */
int Wireless_Receive(int channel, u16 *out) {
    int size;
    u16 irq;
    u32 pos;
    int total;
    int count, i;

    if (gWirelessReceiveTail != sReceiveHead) {
        if ((gWirelessReceivedData[0] >> 8) != channel) {
            return 0;
        }
        size = gWirelessReceiveSizes[sReceiveHead];
        MIi_CpuCopy16(gWirelessReceivedData, out, size);
        *out &= 0xff;
        irq = DisableIme();
        OS_LockMutex(&gWirelessReceiveMutex);
        gWirelessReceiveSizes[sReceiveHead] = 0;
        sReceiveHead = (sReceiveHead + 1) & (QUEUE_LENGTH - 1);
        total = 0;
        for (pos = sReceiveHead; pos != gWirelessReceiveTail;
             pos = (pos + 1) & (QUEUE_LENGTH - 1)) {
            total += gWirelessReceiveSizes[pos];
        }
        total += gWirelessReceiveSizes[gWirelessReceiveTail];
        count = total / 2;
        for (i = 0; i < count; i++) {
            gWirelessReceivedData[i] = gWirelessReceivedData[i + size / 2];
        }
        OS_UnlockMutex(&gWirelessReceiveMutex);
        RestoreIme(irq);
        return size;
    }
    return 0;
}

/* Queues a packet to send; longer data is cut into several. */
BOOL Wireless_Send(int channel, void *buffer, int size) {
    u16 *data = buffer;
    u16 packet[PACKET_SIZE / 2];
    int header;
    int i;
    int remaining;
    u16 irq;
    u32 index;

    if (size > PACKET_SIZE) {
        header = data[0];
        for (i = 2; i + 14 < size;) {
            packet[0] = 0;
            MI_CpuCopyBytes((char *)data + i, packet + 1, 14);
            i += 14;
            if (Wireless_Send(CHANNEL_PART, packet, PACKET_SIZE) == 0) {
                return 0;
            }
        }
        remaining = size - i;
        packet[0] = header;
        MI_CpuCopyBytes((char *)data + i, packet + 1, remaining);
        return Wireless_Send(channel, packet, remaining + 2);
    }
    if (sSendCount >= QUEUE_LENGTH - 1) {
        return 0;
    }
    data[0] |= channel << 8;
    irq = DisableIme();
    OS_LockMutex(&gWirelessSendQueueMutex);
    index = (sSendHead + sSendCount) & (QUEUE_LENGTH - 1);
    MI_CpuCopyBytes(data, &gWirelessSendQueue[index], size);
    gWirelessSendSizes[index] = size;
    sSendCount++;
    OS_UnlockMutex(&gWirelessSendQueueMutex);
    RestoreIme(irq);
    return 1;
}

/* Sends the first packet of the queue. */
void Wireless_SendNext(void) {
    if (Wireless_IsConnected() != 0 && sSendCount != 0 && gWirelessSendIdle != 0) {
        gWirelessSendIdle = 0;
        MI_CpuCopyBytes(&gWirelessSendQueue[sSendHead], gWirelessSendPacket,
                        gWirelessSendSizes[sSendHead]);
        Wh_SendData(gWirelessSendPacket, gWirelessSendSizes[sSendHead], Wireless_OnSent);
        OS_LockMutex(&gWirelessSendQueueMutex);
        sSendHead = (sSendHead + 1) & (QUEUE_LENGTH - 1);
        sSendCount--;
        OS_UnlockMutex(&gWirelessSendQueueMutex);
    }
}

void Wireless_OnReceive(u16 aid, void *data, u16 size) {
    if (data == 0) {
        return;
    }
    Wireless_QueueReceived(data, size, (*(u16 *)data >> 8) == CHANNEL_PART ? TRUE : FALSE);
}

BOOL Wireless_IsRunning(void) {
    return Wh_GetState() != WH_SYSSTATE_STOP;
}

BOOL Wireless_IsConnected(void) {
    if (Wh_GetState() == WH_SYSSTATE_CONNECTED) {
        if (Wireless_IsParent() != 0) {
            return Wireless_GetChildCount() >= 1;
        }
        return 1;
    }
    return 0;
}

BOOL Wireless_IsParent(void) {
    return Wh_GetRole() == ROLE_PACKET_PARENT;
}

/* 0 or 1: only one child can join, and it has bit 1. */
int Wireless_GetChildCount(void) {
    int count = 0;
    if (Wh_GetPresentPlayers() & 2) {
        count++;
    }
    return count;
}

int Wireless_GetLinkLevel(void) {
    if (!Wireless_IsRunning()) {
        return 0;
    }
    return WM_GetLinkLevel();
}

int Wireless_GetState(void) {
    return sState;
}

int Wireless_GetActivity(void) {
    return sTimer;
}

void Wireless_SetActivity(int value) {
    sTimer = value;
}

BOOL Wireless_HasActivity(void) {
    return sTimer > 0;
}

void Wireless_StartSearch(void) {
    int i;
    sMode = MODE_SEARCH;
    for (i = 0; i < PARENT_MAX; i++) {
        gWirelessParentTimers[i] = 0;
    }
}

ParentInfo *Wireless_GetParent(int i) {
    if (i < 0) {
        return 0;
    }
    if (gWirelessParentTimers[i] != 0) {
        return &gWirelessParents[i];
    } else {
        return 0;
    }
}

int Wireless_CountParents(void) {
    int count = 0;
    int i;
    for (i = 0; i < PARENT_MAX; i++) {
        if (gWirelessParentTimers[i] != 0) {
            count++;
        }
    }
    return count;
}

void Wireless_JoinParent(int index) {
    sMode = MODE_CHILD;
    sParentIndex = index;
    sTimer = 0;
}

void Wireless_BecomeParent(void) {
    sMode = MODE_PARENT;
    sTimer = 0;
}

/* One step from the state of the helper towards sMode. */
void Wireless_Update(void) {
    int i;
    u16 channel;

    switch (Wh_GetState()) {
    case WH_SYSSTATE_STOP:
        sState = WIRELESS_OFF;
        Wireless_ClearReceived();
        if (sMode == MODE_SHUTDOWN) {
            sState = WIRELESS_IDLE;
        }
        break;
    case WH_SYSSTATE_IDLE:
        Wireless_ClearReceived();
        switch (sMode) {
        case MODE_STOP:
        case MODE_SHUTDOWN:
            Wh_End();
            break;
        case MODE_SEARCH:
            Wh_StartScan(Wireless_AddParent, gWirelessBroadcastMac, 0);
            break;
        case MODE_PARENT:
            Wh_MeasureChannels();
            break;
        case MODE_CHILD:
            Wh_StartAsChild(ROLE_PACKET_CHILD, &gWirelessParents[sParentIndex]);
            break;
        }
        break;
    case WH_SYSSTATE_SCANNING:
        sState = WIRELESS_LOOKING;
        for (i = 0; i < PARENT_MAX; i++) {
            if (gWirelessParentTimers[i] > 0) {
                gWirelessParentTimers[i]--;
            }
        }
        switch (sMode) {
        case MODE_STOP:
        case MODE_SHUTDOWN:
            WH_Finalize();
            break;
        case MODE_PARENT:
        case MODE_CHILD:
            Wh_StopScan();
            break;
        }
        break;
    case WH_SYSSTATE_CONNECTED:
        sState = Wireless_IsParent() ? WIRELESS_WAITING : WIRELESS_JOINED;
        switch (sMode) {
        case MODE_RESET:
        case MODE_SEARCH:
            Wh_Reset();
            break;
        case MODE_STOP:
        case MODE_SHUTDOWN:
            WH_Finalize();
            break;
        }
        break;
    case WH_SYSSTATE_MEASURECHANNEL:
        channel = Wh_ChooseChannel();
        Wh_StartAsParent(ROLE_PACKET_PARENT, WM_GetNextTgid(), channel);
        break;
    case WH_SYSSTATE_CONNECT_FAIL:
    case WH_SYSSTATE_ERROR:
    case WH_SYSSTATE_FATAL:
        sState = WIRELESS_IDLE;
        Wireless_ClearReceived();
        switch (sMode) {
        case MODE_RESET:
        case MODE_SEARCH:
            Wh_Reset();
            break;
        case MODE_STOP:
            WH_Finalize();
            break;
        }
        break;
    }
}

BOOL Wireless_IsBusy(void) {
    return Wh_GetState() == WH_SYSSTATE_BUSY;
}

void Wireless_Search(void) {
    Wireless_StartSearch();
}

void Wireless_RequestReset(void) {
    sMode = MODE_RESET;
}

void Wireless_RequestStop(void) {
    sMode = MODE_STOP;
}

void Wireless_Init(void) {
    gWirelessSendIdle = 1;
    Wh_Init();
    WM_SetIndCallback(Wireless_OnIndication);
    Wh_SetReceiver(Wireless_OnReceive);
    VBlank_SetWirelessCallback(Wireless_SendNext);
    Wh_SetGameGroup(0x306);
    OS_InitMutex(&gWirelessReceiveMutex);
    OS_InitMutex(&gWirelessSendQueueMutex);
    Wireless_StartSearch();
}

void Wireless_Close(void) {
    Wh_SetLog(0);
    VBlank_SetWirelessCallback(0);
    sMode = MODE_STOP;
}

/* Ends the connection and waits until that is done. */
void Wireless_Shutdown(void) {
    Wh_SetLog(0);
    VBlank_SetWirelessCallback(0);
    if (Wireless_IsRunning() == 0) {
        return;
    }
    sMode = MODE_SHUTDOWN;
    Wireless_Update();
    while (Wh_GetState() == WH_SYSSTATE_BUSY) {
        Os_WaitForVBlank();
    }
}
