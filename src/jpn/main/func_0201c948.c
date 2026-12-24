/* Data over the wireless helper (func_0201f0a0.c): a list of the parents found,
 * a queue of packets to send and a queue of received data.
 *
 * One original file: its variables are all reached through the first of them,
 * data_0218fddc, which only happens when the file defines them. That is also
 * where 0x021900dc comes from: it is data_0218fddc + 0x300, on the way to
 * data_0219012c. The packet being sent has a 32-byte aligned section of its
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

extern const u16 data_020be628[];

extern void func_02005820(void (*callback)(void));
extern BOOL func_0201f79c(void (*callback)(ParentInfo *), const u16 *bssid, u16 channel);
extern int func_0201fb38(void);
extern void func_020203d8(u32 ggid);
extern void func_020203e8(void (*trace)(const char *format, ...));
extern u16 func_02020408(void);
extern int func_02020418(void);
extern int func_02020428(void);
extern void func_02020438(ParentInfo *parent);
extern int func_0202043c(void);
extern u16 func_02020684(void);
extern BOOL func_020207c0(void);
extern BOOL func_020208c0(int mode, u16 tgid, u16 channel);
extern int func_020209d0(int mode, ParentInfo *parent);
extern void func_02020ad0(void (*callback)(u16 aid, void *data, u16 size));
extern BOOL func_02020b24(const void *data, int size, void (*done)(BOOL ok));
extern void func_02020b30(void);
extern void func_02020b4c(void);
extern int func_02020c40(void);
extern void func_0209372c(void);
extern void func_02094688(const void *src, void *dst, u32 size);
extern u16 WM_GetNextTgid(void);
extern int WM_GetLinkLevel(void);
extern int WM_SetIndCallback(void (*callback)(void));

extern u8 data_02191d40[PACKET_SIZE] __attribute__((aligned(32)));  /* the packet being sent */
extern int data_020c5cd0;          /* nothing is being sent */

ParentInfo data_0219052c[PARENT_MAX] = { 0 };
u16 data_0219012c[0x200] = { 0 };  /* received data */
Packet data_0218ff2c[QUEUE_LENGTH] = { 0 };
int data_0218feac[PARENT_MAX] = { 0 };  /* frames until each parent is forgotten */
u16 data_0218fe2c[QUEUE_LENGTH] = { 0 };  /* sizes of the received entries */
u16 data_0218fe6c[QUEUE_LENGTH] = { 0 };  /* sizes of the packets to send */
OSMutex data_0218fdfc = { 0 };  /* of the queue of received data */
OSMutex data_0218fe14 = { 0 };  /* of the queue of packets to send */
static int sMode = 0;
static u32 sSendHead = 0;
static int sState = 0;
static int sTimer = 0;
static int sParentIndex = 0;
static u32 sSendCount = 0;
static u32 sReceiveHead = 0;
u32 data_0218fddc = 0;             /* end of the queue of received data */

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

BOOL func_0201cf4c(void);
BOOL func_0201cf8c(void);
int func_0201cfa4(void);
void func_0201d028(void);

void func_0201c948(BOOL ok) {
    data_020c5cd0 = 1;
}

void func_0201c95c(void) {
}

void func_0201c960(ParentInfo *parent) {
    int i;
    int firstEmpty = -1;

    for (i = 0; i < PARENT_MAX; i++) {
        if (data_0218feac[i] == 0) {
            if (firstEmpty < 0) firstEmpty = i;
        } else if (memcmp(data_0219052c[i].bssid, parent->bssid, 12) == 0) {
            data_0219052c[i] = *parent;
            data_0218feac[i] = PARENT_TIMEOUT;
            return;
        }
    }
    if (firstEmpty < 0) return;
    func_02020438(parent);
    data_0219052c[firstEmpty] = *parent;
    data_0218feac[firstEmpty] = PARENT_TIMEOUT;
}

void func_0201ca34(void) {
    sReceiveHead = 0;
    data_0218fddc = 0;
    MI_CpuFill8(data_0218fe2c, 0, sizeof(data_0218fe2c));
}

/* Adds received data to the queue, or to its last entry. */
void func_0201ca60(u16 *src, int size, BOOL append) {
    char *dst;
    u32 i, end;

    OS_LockMutex(&data_0218fdfc);
    i = sReceiveHead;
    dst = (char *)data_0219012c;
    end = data_0218fddc;
    while (i != end) {
        dst += data_0218fe2c[i];
        i = (i + 1) & (QUEUE_LENGTH - 1);
    }
    if (append) {
        MIi_CpuCopy16(src + 1, dst + (data_0218fe2c[end] + 2), size - 2);
        data_0218fe2c[data_0218fddc] += size - 2;
    } else {
        if (data_0218fe2c[end]) {
            MIi_CpuCopy16(src + 1, dst + (data_0218fe2c[end] + 2), size - 2);
            *(u16 *)dst = *src;
        } else {
            MIi_CpuCopy16(src, dst, size);
        }
        data_0218fe2c[data_0218fddc] += size;
        data_0218fddc = (data_0218fddc + 1) & (QUEUE_LENGTH - 1);
    }
    OS_UnlockMutex(&data_0218fdfc);
}

/* Takes the first entry out of the queue if it is for this channel. */
int func_0201cb84(int channel, u16 *out) {
    int size;
    u16 irq;
    u32 pos;
    int total;
    int count, i;

    if (data_0218fddc != sReceiveHead) {
        if ((data_0219012c[0] >> 8) != channel) return 0;
        size = data_0218fe2c[sReceiveHead];
        MIi_CpuCopy16(data_0219012c, out, size);
        *out &= 0xff;
        irq = DisableIme();
        OS_LockMutex(&data_0218fdfc);
        data_0218fe2c[sReceiveHead] = 0;
        sReceiveHead = (sReceiveHead + 1) & (QUEUE_LENGTH - 1);
        total = 0;
        for (pos = sReceiveHead; pos != data_0218fddc; pos = (pos + 1) & (QUEUE_LENGTH - 1)) {
            total += data_0218fe2c[pos];
        }
        total += data_0218fe2c[data_0218fddc];
        count = total / 2;
        for (i = 0; i < count; i++) {
            data_0219012c[i] = data_0219012c[i + size / 2];
        }
        OS_UnlockMutex(&data_0218fdfc);
        RestoreIme(irq);
        return size;
    }
    return 0;
}

/* Queues a packet to send; longer data is cut into several. */
BOOL func_0201ccc8(int channel, u16 *data, int size) {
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
            if (func_0201ccc8(255, packet, PACKET_SIZE) == 0) return 0;
        }
        remaining = size - i;
        packet[0] = header;
        func_02094688((char *)data + i, packet + 1, remaining);
        return func_0201ccc8(channel, packet, remaining + 2);
    }
    if (sSendCount >= QUEUE_LENGTH - 1) return 0;
    data[0] |= channel << 8;
    irq = DisableIme();
    OS_LockMutex(&data_0218fe14);
    index = (sSendHead + sSendCount) & (QUEUE_LENGTH - 1);
    func_02094688(data, &data_0218ff2c[index], size);
    data_0218fe6c[index] = size;
    sSendCount++;
    OS_UnlockMutex(&data_0218fe14);
    RestoreIme(irq);
    return 1;
}

/* Sends the first packet of the queue. */
void func_0201ce40(void) {
    if (func_0201cf4c() != 0 && sSendCount != 0 && data_020c5cd0 != 0) {
        data_020c5cd0 = 0;
        func_02094688(&data_0218ff2c[sSendHead], data_02191d40, data_0218fe6c[sSendHead]);
        func_02020b24(data_02191d40, data_0218fe6c[sSendHead], func_0201c948);
        OS_LockMutex(&data_0218fe14);
        sSendHead = (sSendHead + 1) & (QUEUE_LENGTH - 1);
        sSendCount--;
        OS_UnlockMutex(&data_0218fe14);
    }
}

void func_0201cf00(u16 aid, void *data, u16 size) {
    if (data == 0) return;
    func_0201ca60(data, size, (*(u16 *)data >> 8) == 0xff ? TRUE : FALSE);
}

BOOL func_0201cf34(void) {
    return func_02020418() != 0;
}

BOOL func_0201cf4c(void) {
    if (func_02020418() == 4) {
        if (func_0201cf8c() != 0) return func_0201cfa4() >= 1;
        return 1;
    }
    return 0;
}

BOOL func_0201cf8c(void) {
    return func_02020428() == 0;
}

int func_0201cfa4(void) {
    int count = 0;
    if (func_02020408() & 2) count++;
    return count;
}

int func_0201cfc0(void) {
    if (!func_0201cf34()) return 0;
    return WM_GetLinkLevel();
}

int func_0201cfdc(void) {
    return sState;
}

int func_0201cfec(void) {
    return sTimer;
}

void func_0201cffc(int value) {
    sTimer = value;
}

BOOL func_0201d00c(void) {
    return sTimer > 0;
}

void func_0201d028(void) {
    int i;
    sMode = 3;
    for (i = 0; i < PARENT_MAX; i++) data_0218feac[i] = 0;
}

ParentInfo *func_0201d05c(int i) {
    if (i < 0) return 0;
    if (data_0218feac[i] != 0) {
        return &data_0219052c[i];
    } else {
        return 0;
    }
}

int func_0201d094(void) {
    int count = 0;
    int i;
    for (i = 0; i < PARENT_MAX; i++) {
        if (data_0218feac[i] != 0) count++;
    }
    return count;
}

void func_0201d0c0(int index) {
    sMode = 5;
    sParentIndex = index;
    sTimer = 0;
}

void func_0201d0e0(void) {
    sMode = 4;
    sTimer = 0;
}

void func_0201d0fc(void) {
    int i;
    u16 channel;

    switch (func_02020418()) {
    case 0:
        sState = 0;
        func_0201ca34();
        if (sMode == 1) sState = 1;
        break;
    case 1:
        func_0201ca34();
        switch (sMode) {
        case 0: case 1: func_02020c40(); break;
        case 3: func_0201f79c(func_0201c960, data_020be628, 0); break;
        case 4: func_0202043c(); break;
        case 5: func_020209d0(1, &data_0219052c[sParentIndex]); break;
        }
        break;
    case 2:
        sState = 3;
        for (i = 0; i < PARENT_MAX; i++) {
            if (data_0218feac[i] > 0) data_0218feac[i]--;
        }
        switch (sMode) {
        case 0: case 1: func_02020b4c(); break;
        case 4: case 5: func_0201fb38(); break;
        }
        break;
    case 4:
        sState = func_0201cf8c() ? 4 : 5;
        switch (sMode) {
        case 2: case 3: func_02020b30(); break;
        case 0: case 1: func_02020b4c(); break;
        }
        break;
    case 7:
        channel = func_02020684();
        func_020208c0(0, WM_GetNextTgid(), channel);
        break;
    case 8: case 9: case 10:
        sState = 1;
        func_0201ca34();
        switch (sMode) {
        case 2: case 3: func_02020b30(); break;
        case 0: func_02020b4c(); break;
        }
        break;
    }
}

BOOL func_0201d2f8(void) {
    return func_02020418() == 3;
}

void func_0201d310(void) {
    func_0201d028();
}

void func_0201d31c(void) {
    sMode = 2;
}

void func_0201d330(void) {
    sMode = 0;
}

void func_0201d344(void) {
    data_020c5cd0 = 1;
    func_020207c0();
    WM_SetIndCallback(func_0201c95c);
    func_02020ad0(func_0201cf00);
    func_02005820(func_0201ce40);
    func_020203d8(0x306);
    OS_InitMutex(&data_0218fdfc);
    OS_InitMutex(&data_0218fe14);
    func_0201d028();
}

void func_0201d3ac(void) {
    func_020203e8(0);
    func_02005820(0);
    sMode = 0;
}

/* Ends the connection and waits until that is done. */
void func_0201d3d4(void) {
    func_020203e8(0);
    func_02005820(0);
    if (func_0201cf34() == 0) return;
    sMode = 1;
    func_0201d0fc();
    while (func_02020418() == 3) func_0209372c();
}
