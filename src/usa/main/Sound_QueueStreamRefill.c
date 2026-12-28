#include <nitro/os_sync.h>
#include <nnsys/fnd.h>

typedef struct {
    char pad[0xba];
    short count;
} Obj;
typedef struct {
    int link[2];
    unsigned int owner;
    int x;
    int y;
    int value;
} Record;
typedef struct {
    char pad[0x64];
    unsigned int flag;
} ctx_020919d8_t;
extern char gSoundStreamPendingRequests[];
extern ctx_020919d8_t gSoundStreamThread;
extern void *Sound_TakeFreeStreamRequest(void);

/* The stream's SndStrmCallback: queues the refill for the stream thread. Nothing is queued for the
 * call at set-up (status 0). */
void Sound_QueueStreamRefill(int status, int channelCount, void **buffers, unsigned int length,
                             int format, void *arg) {
    Record *rec;
    unsigned int owner;
    if (status != 0) {
    owner = (unsigned int)arg;
    if (((Obj *)owner)->count >= 3) {
        OS_WakeupThreadDirect(&gSoundStreamThread);
        return;
    }
    rec = Sound_TakeFreeStreamRequest();
    if (rec != 0) {
        rec->owner = (Obj *)owner;
        rec->x = (int)buffers[0];
        rec->y = (int)buffers[1];
        rec->value = length;
        ((Obj *)owner)->count++;
        NNS_FndAppendListObject(gSoundStreamPendingRequests, (char *)rec);
    }
    OS_WakeupThreadDirect(&gSoundStreamThread);
}
}



