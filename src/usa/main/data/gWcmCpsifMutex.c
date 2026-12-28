#include <nitro/os_thread.h>

/* The end of WcmCpsifWork (game/library_objects.h), from its mutex on. */
typedef struct {
    OSMutex mutex;      /* held while a frame is sent */
    int sendResult;     /* 0 is success */
    void (*recvCallback)(void *, void *, void *, unsigned short);
} WcmCpsifWorkEnd;

WcmCpsifWorkEnd gWcmCpsifMutex;
