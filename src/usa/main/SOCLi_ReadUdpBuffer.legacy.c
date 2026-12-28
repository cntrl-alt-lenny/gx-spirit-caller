/* SOCLi_ReadUdpBuffer: receive one datagram. Waits for a packet when `flags` & 1 is
 * set, copies at most `size` bytes of it, and reports its tag and value.
 * Returns the packet's own size, -6 when nothing is waiting, or -56 when the
 * socket went away during the wait. A `mode` other than 0 leaves the packet queued. */
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

typedef unsigned short u16;
typedef unsigned int u32;
typedef struct Packet {
    struct Packet *next;
    u16 size;
    u16 tag;
    u32 value;
} Packet; /* the data follows */
/* `tail` and `head` are also written by SOCLi_UdpRecvCallback, the receive callback that
 * SOCLi_CreateSocketCallBack installs: it appends a packet and wakes `queue`, on which this
 * function sleeps. The original reads `head` once before interrupts are off and
 * does not use that value, which only happens for a volatile member. */
typedef struct {
    char pad0[0xfe];
    signed char mode;
    char padff;
    Packet *volatile tail;
    Packet *volatile head;
    u16 used;
    u16 limit;
    u32 queue[2];
} State;

typedef struct {
    char pad0[0x64];
    State *state;
    char pad68[8];
    short flags; /* 0x1 open */
} Socket;

typedef struct {
    char pad0[0x1c];
    void (*free)(void *);
} Allocator;

extern Allocator *gSoclConfig;
/* The definition takes the socket as an int; with a cast to int here the bytes differ. */
/* This caller keeps the socket pointer live across the wait. Passing an int changes the loop. */
extern int SOCL_SocketIsInvalid(Socket *socket);
extern void func_02094688(const void *src, void *dst, u32 size);

static inline int is_open(const Socket *socket) {
    int open = 0;

    if (socket != 0) {
        open = (socket->flags & 1) != 0;
    }
    return open;
}

int SOCLi_ReadUdpBuffer(Socket *socket, void *dst, int size, u16 *tag, u32 *value, int flags) {
    State *state = socket->state;
    Packet *packet = state->head;
    int irq = OS_DisableIrq();
    int result;

    packet = state->head;
    while (packet == 0) {
        if (!(flags & 1)) {
            result = -6;
            break;
        }
        OS_SleepThread(state->queue);
        if (SOCL_SocketIsInvalid(socket) != 0 || !is_open(socket)) {
            result = -56;
            break;
        }
        packet = state->head;
    }
    if (packet != 0) {
        if (size > packet->size) {
            size = packet->size;
        }
        func_02094688(packet + 1, dst, size);
        if (tag != 0) {
            *tag = packet->tag;
        }
        if (value != 0) {
            *value = packet->value;
        }
        result = packet->size;
        if (state->mode == 0) {
            state->head = packet->next;
            if (packet->next == 0) {
                state->tail = 0;
            }
            gSoclConfig->free(packet);
            state->used -= result;
        }
    }
    OS_RestoreIrq(irq);
    return result;
}
