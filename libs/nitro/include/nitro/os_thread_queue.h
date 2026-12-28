#ifndef NITRO_OS_THREAD_QUEUE_H_
#define NITRO_OS_THREAD_QUEUE_H_

typedef struct OSThread OSThread;

/* Threads that wait for something, 8 bytes. Evidence: OSi_RemoveSpecifiedLinkFromQueue unlinks from
 * both ends. */
typedef struct OSThreadQueue {
    OSThread *head;
    OSThread *tail;
} OSThreadQueue;

#endif
