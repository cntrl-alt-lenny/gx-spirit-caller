/* Data over the wireless helper (Wh_GetErrorName.c): a list of the parents found,
 * a queue of packets to send and a queue of received data.
 *
 * One original file: its variables are all reached through the first of them,
 * gWirelessReceiveTail, which only happens when the file defines them. That is also
 * where 0x021901bc comes from: it is gWirelessReceiveTail + 0x300, on the way to
 * data_0219020c. The packet being sent has a 32-byte aligned section of its
 * own after them, which dsd cannot list as a second range of this file. */
#include <nitro/os_thread.h>
#include <nitro/mi.h>
#include <nitro/os_sync.h>
#include <runtime/string.h>

#define PARENT_MAX 32
#define QUEUE_LENGTH 32
#define PACKET_SIZE 16
#define PARENT_TIMEOUT 150         /* frames until a parent is forgotten */
#define REG_IME (*(volatile u16 *)0x04000208)

typedef struct {
    int unk0;
    u8 bssid[12];
    int unk10[0x2c];
} ParentInfo;

typedef struct { u16 data[PACKET_SIZE / 2]; } Packet;

extern const u16 data_020be71c[];

extern void VBlank_SetWirelessCallback(void (*callback)(void));
extern BOOL Wh_StartScan(void (*callback)(ParentInfo *), const u16 *mac, u16 channel);
extern int Wh_StopScan(void);
extern void Wh_SetGameGroup(u32 gameGroup);
extern void Wh_SetLog(void (*callback)(const char *format, ...));
extern u16 Wh_GetPresentPlayers(void);
extern int Wh_GetState(void);
extern int Wh_GetRole(void);
extern void func_0202048c(ParentInfo *parent);
extern int Wh_MeasureChannels(void);
extern u16 Wh_ChooseChannel(void);
extern BOOL Wh_Init(void);
extern BOOL Wh_StartAsParent(int mode, u16 sessionId, u16 channel);
extern int Wh_StartAsChild(int mode, ParentInfo *parent);
extern void Wh_SetReceiver(void (*callback)(u16 aid, void *data, u16 size));
extern BOOL Wh_SendData(const void *data, int size, void (*done)(BOOL ok));
extern void Wh_Reset(void);
extern void WH_Finalize(void);
extern int Wh_End(void);
extern void func_02093820(void);
extern void func_02094688(const void *src, void *dst, u32 size);
extern u16 WM_GetNextTgid(void);
extern int WM_GetLinkLevel(void);
extern int WM_SetIndCallback(void (*callback)(void));

extern u8 data_02191e20[PACKET_SIZE] __attribute__((aligned(32)));  /* the packet being sent */
extern int data_020c5db0;          /* nothing is being sent */

ParentInfo data_0219060c[PARENT_MAX] = { 0 };
u16 data_0219020c[0x200] = { 0 };  /* received data */
Packet data_0219000c[QUEUE_LENGTH] = { 0 };
int data_0218ff8c[PARENT_MAX] = { 0 };  /* frames until each parent is forgotten */
u16 data_0218ff0c[QUEUE_LENGTH] = { 0 };  /* sizes of the received entries */
u16 data_0218ff4c[QUEUE_LENGTH] = { 0 };  /* sizes of the packets to send */
OSMutex data_0218fedc = { 0 };  /* of the queue of received data */
OSMutex data_0218fef4 = { 0 };  /* of the queue of packets to send */
static int sMode = 0;
static u32 sSendHead = 0;
static int sState = 0;
static int sTimer = 0;
static int sParentIndex = 0;
static u32 sSendCount = 0;
static u32 sReceiveHead = 0;
u32 gWirelessReceiveTail = 0;             /* end of the queue of received data */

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
    data_020c5db0 = 1;
}

void func_0201c9b0(void) {
}

void Wireless_AddParent(ParentInfo *parent) {
    int i;
    int firstEmpty = -1;

    for (i = 0; i < PARENT_MAX; i++) {
        if (data_0218ff8c[i] == 0) {
            if (firstEmpty < 0) firstEmpty = i;
        } else if (memcmp(data_0219060c[i].bssid, parent->bssid, 12) == 0) {
            data_0219060c[i] = *parent;
            data_0218ff8c[i] = PARENT_TIMEOUT;
            return;
        }
    }
    if (firstEmpty < 0) return;
    func_0202048c(parent);
    data_0219060c[firstEmpty] = *parent;
    data_0218ff8c[firstEmpty] = PARENT_TIMEOUT;
}

void Wireless_ClearReceived(void) {
    sReceiveHead = 0;
    gWirelessReceiveTail = 0;
    MI_CpuFill8(data_0218ff0c, 0, sizeof(data_0218ff0c));
}

/* Adds received data to the queue, or to its last entry. */
void Wireless_QueueReceived(u16 *src, int size, BOOL append) {
    char *dst;
    u32 i, end;

    OS_LockMutex(&data_0218fedc);
    i = sReceiveHead;
    dst = (char *)data_0219020c;
    end = gWirelessReceiveTail;
    while (i != end) {
        dst += data_0218ff0c[i];
        i = (i + 1) & (QUEUE_LENGTH - 1);
    }
    if (append) {
        MIi_CpuCopy16(src + 1, dst + (data_0218ff0c[end] + 2), size - 2);
        data_0218ff0c[gWirelessReceiveTail] += size - 2;
    } else {
        if (data_0218ff0c[end]) {
            MIi_CpuCopy16(src + 1, dst + (data_0218ff0c[end] + 2), size - 2);
            *(u16 *)dst = *src;
        } else {
            MIi_CpuCopy16(src, dst, size);
        }
        data_0218ff0c[gWirelessReceiveTail] += size;
        gWirelessReceiveTail = (gWirelessReceiveTail + 1) & (QUEUE_LENGTH - 1);
    }
    OS_UnlockMutex(&data_0218fedc);
}

/* Takes the first entry out of the queue if it is for this channel. */
int Wireless_Receive(int channel, u16 *out) {
    int size;
    u16 irq;
    u32 pos;
    int total;
    int count, i;

    if (gWirelessReceiveTail != sReceiveHead) {
        if ((data_0219020c[0] >> 8) != channel) return 0;
        size = data_0218ff0c[sReceiveHead];
        MIi_CpuCopy16(data_0219020c, out, size);
        *out &= 0xff;
        irq = DisableIme();
        OS_LockMutex(&data_0218fedc);
        data_0218ff0c[sReceiveHead] = 0;
        sReceiveHead = (sReceiveHead + 1) & (QUEUE_LENGTH - 1);
        total = 0;
        for (pos = sReceiveHead; pos != gWirelessReceiveTail; pos = (pos + 1) & (QUEUE_LENGTH - 1)) {
            total += data_0218ff0c[pos];
        }
        total += data_0218ff0c[gWirelessReceiveTail];
        count = total / 2;
        for (i = 0; i < count; i++) {
            data_0219020c[i] = data_0219020c[i + size / 2];
        }
        OS_UnlockMutex(&data_0218fedc);
        RestoreIme(irq);
        return size;
    }
    return 0;
}

/* Queues a packet to send; longer data is cut into several. */
BOOL Wireless_Send(int channel, u16 *data, int size) {
    u16 packet[PACKET_SIZE / 2];
    int header;
    int i;
    int remaining;
    u16 irq;
    u32 index;

    if (size > PACKET_SIZE) {
        header = data[0];
        for (i = 2; i + 14 < size; ) {
            packet[0] = 0;
            func_02094688((char *)data + i, packet + 1, 14);
            i += 14;
            if (Wireless_Send(255, packet, PACKET_SIZE) == 0) return 0;
        }
        remaining = size - i;
        packet[0] = header;
        func_02094688((char *)data + i, packet + 1, remaining);
        return Wireless_Send(channel, packet, remaining + 2);
    }
    if (sSendCount >= QUEUE_LENGTH - 1) return 0;
    data[0] |= channel << 8;
    irq = DisableIme();
    OS_LockMutex(&data_0218fef4);
    index = (sSendHead + sSendCount) & (QUEUE_LENGTH - 1);
    func_02094688(data, &data_0219000c[index], size);
    data_0218ff4c[index] = size;
    sSendCount++;
    OS_UnlockMutex(&data_0218fef4);
    RestoreIme(irq);
    return 1;
}

/* Sends the first packet of the queue. */
void Wireless_SendNext(void) {
    if (Wireless_IsConnected() != 0 && sSendCount != 0 && data_020c5db0 != 0) {
        data_020c5db0 = 0;
        func_02094688(&data_0219000c[sSendHead], data_02191e20, data_0218ff4c[sSendHead]);
        Wh_SendData(data_02191e20, data_0218ff4c[sSendHead], Wireless_OnSent);
        OS_LockMutex(&data_0218fef4);
        sSendHead = (sSendHead + 1) & (QUEUE_LENGTH - 1);
        sSendCount--;
        OS_UnlockMutex(&data_0218fef4);
    }
}

void Wireless_OnReceive(u16 aid, void *data, u16 size) {
    if (data == 0) return;
    Wireless_QueueReceived(data, size, (*(u16 *)data >> 8) == 0xff ? TRUE : FALSE);
}

BOOL Wireless_IsRunning(void) {
    return Wh_GetState() != 0;
}

BOOL Wireless_IsConnected(void) {
    if (Wh_GetState() == 4) {
        if (Wireless_IsParent() != 0) return Wireless_GetChildCount() >= 1;
        return 1;
    }
    return 0;
}

BOOL Wireless_IsParent(void) {
    return Wh_GetRole() == 0;
}

int Wireless_GetChildCount(void) {
    int count = 0;
    if (Wh_GetPresentPlayers() & 2) count++;
    return count;
}

int Wireless_GetLinkLevel(void) {
    if (!Wireless_IsRunning()) return 0;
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
    sMode = 3;
    for (i = 0; i < PARENT_MAX; i++) data_0218ff8c[i] = 0;
}

ParentInfo *Wireless_GetParent(int i) {
    if (i < 0) return 0;
    if (data_0218ff8c[i] != 0) {
        return &data_0219060c[i];
    } else {
        return 0;
    }
}

int Wireless_CountParents(void) {
    int count = 0;
    int i;
    for (i = 0; i < PARENT_MAX; i++) {
        if (data_0218ff8c[i] != 0) count++;
    }
    return count;
}

void Wireless_JoinParent(int index) {
    sMode = 5;
    sParentIndex = index;
    sTimer = 0;
}

void Wireless_BecomeParent(void) {
    sMode = 4;
    sTimer = 0;
}

void Wireless_Update(void) {
    int i;
    u16 channel;

    switch (Wh_GetState()) {
    case 0:
        sState = 0;
        Wireless_ClearReceived();
        if (sMode == 1) sState = 1;
        break;
    case 1:
        Wireless_ClearReceived();
        switch (sMode) {
        case 0: case 1: Wh_End(); break;
        case 3: Wh_StartScan(Wireless_AddParent, data_020be71c, 0); break;
        case 4: Wh_MeasureChannels(); break;
        case 5: Wh_StartAsChild(1, &data_0219060c[sParentIndex]); break;
        }
        break;
    case 2:
        sState = 3;
        for (i = 0; i < PARENT_MAX; i++) {
            if (data_0218ff8c[i] > 0) data_0218ff8c[i]--;
        }
        switch (sMode) {
        case 0: case 1: WH_Finalize(); break;
        case 4: case 5: Wh_StopScan(); break;
        }
        break;
    case 4:
        sState = Wireless_IsParent() ? 4 : 5;
        switch (sMode) {
        case 2: case 3: Wh_Reset(); break;
        case 0: case 1: WH_Finalize(); break;
        }
        break;
    case 7:
        channel = Wh_ChooseChannel();
        Wh_StartAsParent(0, WM_GetNextTgid(), channel);
        break;
    case 8: case 9: case 10:
        sState = 1;
        Wireless_ClearReceived();
        switch (sMode) {
        case 2: case 3: Wh_Reset(); break;
        case 0: WH_Finalize(); break;
        }
        break;
    }
}

BOOL Wireless_IsBusy(void) {
    return Wh_GetState() == 3;
}

void Wireless_Search(void) {
    Wireless_StartSearch();
}

void Wireless_RequestReset(void) {
    sMode = 2;
}

void Wireless_RequestStop(void) {
    sMode = 0;
}

void Wireless_Init(void) {
    data_020c5db0 = 1;
    Wh_Init();
    WM_SetIndCallback(func_0201c9b0);
    Wh_SetReceiver(Wireless_OnReceive);
    VBlank_SetWirelessCallback(Wireless_SendNext);
    Wh_SetGameGroup(0x306);
    OS_InitMutex(&data_0218fedc);
    OS_InitMutex(&data_0218fef4);
    Wireless_StartSearch();
}

void Wireless_Close(void) {
    Wh_SetLog(0);
    VBlank_SetWirelessCallback(0);
    sMode = 0;
}

/* Ends the connection and waits until that is done. */
void Wireless_Shutdown(void) {
    Wh_SetLog(0);
    VBlank_SetWirelessCallback(0);
    if (Wireless_IsRunning() == 0) return;
    sMode = 1;
    Wireless_Update();
    while (Wh_GetState() == 3) func_02093820();
}
