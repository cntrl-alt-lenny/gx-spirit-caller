#include <nitro/os_thread.h>
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>
#include <nnsys/fnd.h>
#include "../game/sound.h"
#include "game/library_objects.h"

extern void Sound_ReleaseStreamChannels(SoundStreamPlayer *player);
extern void Sound_FreeStreamBlocks(SoundStreamPlayer *player);
extern void Sound_StartStreamRamp88(SoundStreamPlayer *player, int target, unsigned short frames);
extern void NNS_SndStrmStop(SndStrm *strm);
extern void NNS_SndStrmFreeChannel(SndStrm *strm);
extern char gSoundLoaderMutex[];        /* the mutex of loading */
extern char gSoundStreamMutex[];        /* the mutex of the streams */

/* Stops a player and frees it; with fadeFrames, starts a fade to the stop instead. */
void Sound_StopStream(SoundStreamPlayer *player, unsigned short fadeFrames) {
    int irq;
    SoundStreamNode *node;

    if (!player) {
        return;
    }
    if (fadeFrames) {
        player->flags |= SOUND_STREAM_FADE_STOP;
        Sound_StartStreamRamp88(player, 0, fadeFrames);
        return;
    }
    gSoundLoaderMutexWanted = 1;
    OS_LockMutex(gSoundLoaderMutex);
    OS_LockMutex(gSoundStreamMutex);
    player->flags |= SOUND_STREAM_STOPPED;
    NNS_SndStrmStop((SndStrm *)player->strm);
    if (!(player->flags & SOUND_STREAM_NOT_STARTED)) {
        NNS_SndStrmFreeChannel((SndStrm *)player->strm);
        Sound_ReleaseStreamChannels(player);
    }
    irq = OS_DisableIrq();
    node = 0;
    for (;;) {
        node = (SoundStreamNode *)NNS_FndGetNextListObject(gSoundStreamPendingRequests, node);
        if (!node) {
            break;
        }
        if (node->player == player) {
            NNS_FndRemoveListObject(gSoundStreamPendingRequests, node);
            NNS_FndAppendListObject(gSoundFreeStreamRequests, node);
        }
    }
    OS_RestoreIrq(irq);
    Sound_FreeStreamBlocks(player);
    player->flags = 0;
    *player->owner = 0;
    OS_UnlockMutex((OSMutex *)gSoundStreamMutex);
    OS_UnlockMutex((OSMutex *)gSoundLoaderMutex);
    gSoundLoaderMutexWanted = 0;
}
