#ifndef GAME_WCM_STATE_H_
#define GAME_WCM_STATE_H_

#include "../game/library_objects.h"
#include <nitro/os_thread_queue.h>

extern WcmWork *gWcmWork;
/* Seen here as one WcmCpsifWork, though it spans three data: gWcmCpsifWork (0x00, 4 bytes),
 * gWCM_SendDcfThreadQueue (0x04, 8 bytes) and gWcmCpsifMutex (0x0c: the mutex, then sendResult and
 * recvCallback). The code reaches the fields from the first one's address; with three separate
 * objects the bytes differ. */
extern WcmCpsifWork gWcmCpsifWork;
extern OSThreadQueue gWCM_SendDcfThreadQueue;
extern unsigned char gWcmRssiRingIndex;
extern unsigned char gWcmRssiHistory[16];

#endif /* GAME_WCM_STATE_H_ */
