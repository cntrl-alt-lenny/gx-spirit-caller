#ifndef GAME_WIRELESS_MUTEX_H_
#define GAME_WIRELESS_MUTEX_H_

#include <nitro/os_thread.h>

typedef struct {
    OSMutex mutex;      /* held while a frame is sent */
    int sendResult;     /* 0 is success */
    void (*recvCallback)(void *, void *, unsigned char *, unsigned int);
} WcmCpsifWorkEnd;
extern WcmCpsifWorkEnd gWcmCpsifMutex;

extern int WcmCpsifTryLockMutexInIRQ(OSMutex *o);
extern void WcmCpsifUnlockMutexInIRQ(OSMutex *mutex);

#endif
