#include "../game/sound_load.h"
#include "../game/sound_stream.h"
#include <nitro/os_sync.h>
#include <nitro/os_thread.h>
#include <nnsys/fnd.h>
#include "../game/sound.h"

extern OSThread gSoundStreamThread;

/* The set-up call (status 0) queues no work. */
void Sound_QueueStreamRefill(int status, int channelCount, void **buffers, unsigned int length,
                             int format, void *arg) {
    SoundStreamNode *rec;
    SoundStreamPlayer *owner;

    if (status != 0) {
        owner = arg;
        if (owner->queuedCount >= 3) {
            OS_WakeupThreadDirect(&gSoundStreamThread);
            return;
        }
        rec = Sound_TakeFreeStreamRequest();
        if (rec != 0) {
            rec->player = owner;
            rec->dest[0] = buffers[0];
            rec->dest[1] = buffers[1];
            rec->size = length;
            owner->queuedCount++;
            NNS_FndAppendListObject(&gSoundStreamPendingRequests, rec);
        }
        OS_WakeupThreadDirect(&gSoundStreamThread);
    }
}



