#ifndef GAME_PACKET_QUEUE_H_
#define GAME_PACKET_QUEUE_H_

typedef void *(*Allocate)(int, int);
typedef void (*Release)(void *);

typedef struct PacketQueue {
    unsigned int head, tail, size;
    unsigned char *buffer;
    Allocate allocate;
    Release release;
} PacketQueue;

extern PacketQueue *gCurrentPacketQueue;

void PacketQueue_SetAllocator(PacketQueue *obj, Allocate allocate, Release release);
PacketQueue *PacketQueue_GetCurrent(void);
void PacketQueue_Create(PacketQueue *queue, Allocate allocate, Release release, int size);
void PacketQueue_Free(PacketQueue *queue);
int PacketQueue_Add(PacketQueue *queue, int type, const void *src, unsigned int length);
void *PacketQueue_Peek(PacketQueue *queue, unsigned int *length);
void PacketQueue_Drop(PacketQueue *queue);

#endif /* GAME_PACKET_QUEUE_H_ */
