/* Data over the wireless helper (func_0201f0f4.c): a list of the parents found,
 * a queue of packets to send and a queue of received data.
 *
 * One original file: its variables are all reached through the first of them,
 * data_0218febc, which only happens when the file defines them. That is also
 * where 0x021901bc comes from: it is data_0218febc + 0x300, on the way to
 * data_0219020c. The packet being sent has a 32-byte aligned section of its
 * own after them, which dsd cannot list as a second range of this file. */
#include <nitro/os_thread.h>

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

extern void func_0200583c(void (*callback)(void));
extern int func_0201f7f0(void (*callback)(ParentInfo *), const u16 *bssid, int channel);
extern int func_0201fb8c(void);
extern void func_0202042c(u32 ggid);
extern void func_0202043c(int x);
extern int func_0202045c(void);
extern int func_0202046c(void);
extern int func_0202047c(void);
extern void func_0202048c(ParentInfo *parent);
extern int func_02020490(void);
extern int func_020206d8(void);
extern void func_02020814(int *p);
extern int func_02020914(int mode, u16 tgid, int channel);
extern int func_02020a24(int mode, ParentInfo *parent);
extern void func_02020b24(void (*callback)(int aid, u16 *data, int size));
extern int func_02020b78(void *data, u16 size, void (*callback)(void));
extern int func_02020b84(void);
extern void func_02020ba0(void);
extern int func_02020c94(void);
extern void func_02092748(OSMutex *mutex);
extern void func_020927b8(OSMutex *mutex);
extern void func_02092844(OSMutex *mutex);
extern void func_02093820(void);
extern void func_020944a4(const void *src, void *dst, u32 size);
extern void func_020945f4(void *dst, int value, u32 size);
extern void func_02094688(const void *src, void *dst, u32 size);
extern u16 func_0209e124(void);
extern int func_0209e450(int x);
extern void func_0209e8d0(void (*callback)(void));
extern int func_020a7440(const void *a, const void *b, u32 size);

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
u32 data_0218febc = 0;             /* end of the queue of received data */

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

BOOL func_0201cfa0(void);
BOOL func_0201cfe0(void);
int func_0201cff8(void);
void func_0201d07c(void);

void func_0201c99c(void) {
    data_020c5db0 = 1;
}

void func_0201c9b0(void) {
}

void func_0201c9b4(ParentInfo *parent) {
    int i;
    int firstEmpty = -1;

    for (i = 0; i < PARENT_MAX; i++) {
        if (data_0218ff8c[i] == 0) {
            if (firstEmpty < 0) firstEmpty = i;
        } else if (func_020a7440(data_0219060c[i].bssid, parent->bssid, 12) == 0) {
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

void func_0201ca88(void) {
    sReceiveHead = 0;
    data_0218febc = 0;
    func_020945f4(data_0218ff0c, 0, sizeof(data_0218ff0c));
}

/* Adds received data to the queue, or to its last entry. */
void func_0201cab4(u16 *src, int size, BOOL append) {
    char *dst;
    u32 i, end;

    func_020927b8(&data_0218fedc);
    i = sReceiveHead;
    dst = (char *)data_0219020c;
    end = data_0218febc;
    while (i != end) {
        dst += data_0218ff0c[i];
        i = (i + 1) & (QUEUE_LENGTH - 1);
    }
    if (append) {
        func_020944a4(src + 1, dst + (data_0218ff0c[end] + 2), size - 2);
        data_0218ff0c[data_0218febc] += size - 2;
    } else {
        if (data_0218ff0c[end]) {
            func_020944a4(src + 1, dst + (data_0218ff0c[end] + 2), size - 2);
            *(u16 *)dst = *src;
        } else {
            func_020944a4(src, dst, size);
        }
        data_0218ff0c[data_0218febc] += size;
        data_0218febc = (data_0218febc + 1) & (QUEUE_LENGTH - 1);
    }
    func_02092748(&data_0218fedc);
}

/* Takes the first entry out of the queue if it is for this channel. */
int func_0201cbd8(int channel, u16 *out) {
    int size;
    u16 irq;
    u32 pos;
    int total;
    int count, i;

    if (data_0218febc != sReceiveHead) {
        if ((data_0219020c[0] >> 8) != channel) return 0;
        size = data_0218ff0c[sReceiveHead];
        func_020944a4(data_0219020c, out, size);
        *out &= 0xff;
        irq = DisableIme();
        func_020927b8(&data_0218fedc);
        data_0218ff0c[sReceiveHead] = 0;
        sReceiveHead = (sReceiveHead + 1) & (QUEUE_LENGTH - 1);
        total = 0;
        for (pos = sReceiveHead; pos != data_0218febc; pos = (pos + 1) & (QUEUE_LENGTH - 1)) {
            total += data_0218ff0c[pos];
        }
        total += data_0218ff0c[data_0218febc];
        count = total / 2;
        for (i = 0; i < count; i++) {
            data_0219020c[i] = data_0219020c[i + size / 2];
        }
        func_02092748(&data_0218fedc);
        RestoreIme(irq);
        return size;
    }
    return 0;
}

/* Queues a packet to send; longer data is cut into several. */
BOOL func_0201cd1c(int channel, u16 *data, int size) {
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
            if (func_0201cd1c(255, packet, PACKET_SIZE) == 0) return 0;
        }
        remaining = size - i;
        packet[0] = header;
        func_02094688((char *)data + i, packet + 1, remaining);
        return func_0201cd1c(channel, packet, remaining + 2);
    }
    if (sSendCount >= QUEUE_LENGTH - 1) return 0;
    data[0] |= channel << 8;
    irq = DisableIme();
    func_020927b8(&data_0218fef4);
    index = (sSendHead + sSendCount) & (QUEUE_LENGTH - 1);
    func_02094688(data, &data_0219000c[index], size);
    data_0218ff4c[index] = size;
    sSendCount++;
    func_02092748(&data_0218fef4);
    RestoreIme(irq);
    return 1;
}

/* Sends the first packet of the queue. */
void func_0201ce94(void) {
    if (func_0201cfa0() != 0 && sSendCount != 0 && data_020c5db0 != 0) {
        data_020c5db0 = 0;
        func_02094688(&data_0219000c[sSendHead], data_02191e20, data_0218ff4c[sSendHead]);
        func_02020b78(data_02191e20, data_0218ff4c[sSendHead], func_0201c99c);
        func_020927b8(&data_0218fef4);
        sSendHead = (sSendHead + 1) & (QUEUE_LENGTH - 1);
        sSendCount--;
        func_02092748(&data_0218fef4);
    }
}

void func_0201cf54(int aid, u16 *data, int size) {
    if (data == 0) return;
    func_0201cab4(data, size, (data[0] >> 8) == 0xff ? TRUE : FALSE);
}

BOOL func_0201cf88(void) {
    return func_0202046c() != 0;
}

BOOL func_0201cfa0(void) {
    if (func_0202046c() == 4) {
        if (func_0201cfe0() != 0) return func_0201cff8() >= 1;
        return 1;
    }
    return 0;
}

BOOL func_0201cfe0(void) {
    return func_0202047c() == 0;
}

int func_0201cff8(void) {
    int count = 0;
    if (func_0202045c() & 2) count++;
    return count;
}

int func_0201d014(void) {
    int connected = func_0201cf88();
    if (connected == 0) return 0;
    return func_0209e450(connected);
}

int func_0201d030(void) {
    return sState;
}

int func_0201d040(void) {
    return sTimer;
}

void func_0201d050(int value) {
    sTimer = value;
}

BOOL func_0201d060(void) {
    return sTimer > 0;
}

void func_0201d07c(void) {
    int i;
    sMode = 3;
    for (i = 0; i < PARENT_MAX; i++) data_0218ff8c[i] = 0;
}

ParentInfo *func_0201d0b0(int i) {
    if (i < 0) return 0;
    if (data_0218ff8c[i] != 0) {
        return &data_0219060c[i];
    } else {
        return 0;
    }
}

int func_0201d0e8(void) {
    int count = 0;
    int i;
    for (i = 0; i < PARENT_MAX; i++) {
        if (data_0218ff8c[i] != 0) count++;
    }
    return count;
}

void func_0201d114(int index) {
    sMode = 5;
    sParentIndex = index;
    sTimer = 0;
}

void func_0201d134(void) {
    sMode = 4;
    sTimer = 0;
}

void func_0201d150(void) {
    int i;
    int channel;

    switch (func_0202046c()) {
    case 0:
        sState = 0;
        func_0201ca88();
        if (sMode == 1) sState = 1;
        break;
    case 1:
        func_0201ca88();
        switch (sMode) {
        case 0: case 1: func_02020c94(); break;
        case 3: func_0201f7f0(func_0201c9b4, data_020be71c, 0); break;
        case 4: func_02020490(); break;
        case 5: func_02020a24(1, &data_0219060c[sParentIndex]); break;
        }
        break;
    case 2:
        sState = 3;
        for (i = 0; i < PARENT_MAX; i++) {
            if (data_0218ff8c[i] > 0) data_0218ff8c[i]--;
        }
        switch (sMode) {
        case 0: case 1: func_02020ba0(); break;
        case 4: case 5: func_0201fb8c(); break;
        }
        break;
    case 4:
        sState = func_0201cfe0() ? 4 : 5;
        switch (sMode) {
        case 2: case 3: func_02020b84(); break;
        case 0: case 1: func_02020ba0(); break;
        }
        break;
    case 7:
        channel = func_020206d8();
        func_02020914(0, func_0209e124(), channel);
        break;
    case 8: case 9: case 10:
        sState = 1;
        func_0201ca88();
        switch (sMode) {
        case 2: case 3: func_02020b84(); break;
        case 0: func_02020ba0(); break;
        }
        break;
    }
}

BOOL func_0201d34c(void) {
    return func_0202046c() == 3;
}

void func_0201d364(void) {
    func_0201d07c();
}

void func_0201d370(void) {
    sMode = 2;
}

void func_0201d384(void) {
    sMode = 0;
}

void func_0201d398(void) {
    data_020c5db0 = 1;
    func_02020814(&data_020c5db0);
    func_0209e8d0(func_0201c9b0);
    func_02020b24(func_0201cf54);
    func_0200583c(func_0201ce94);
    func_0202042c(0x306);
    func_02092844(&data_0218fedc);
    func_02092844(&data_0218fef4);
    func_0201d07c();
}

void func_0201d400(void) {
    func_0202043c(0);
    func_0200583c(0);
    sMode = 0;
}

/* Ends the connection and waits until that is done. */
void func_0201d428(void) {
    func_0202043c(0);
    func_0200583c(0);
    if (func_0201cf88() == 0) return;
    sMode = 1;
    func_0201d150();
    while (func_0202046c() == 3) func_02093820();
}
