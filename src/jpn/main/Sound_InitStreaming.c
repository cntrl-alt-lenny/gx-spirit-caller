#include <nitro/fs.h>
#include <nitro/os_sync.h>
#include <nnsys/fnd.h>
#include "../game/sound.h"
#include "game/library_objects.h"
#include "../game/file_system.h"

#define STREAM_NODE_COUNT 24
#define STREAM_STACK_SIZE 0x600

extern SoundStreamNode gSoundStreamNodes[STREAM_NODE_COUNT];
extern unsigned char gSoundStreamChannelsUsed[SOUND_HW_CHANNEL_COUNT];    /* 1: the channel is taken */
/* stack is gSoundStreamStack, the memory of the stream thread's stack */
extern struct { int unk0; char *stack; } data_0219cf88;
extern char gSoundStreamThread[];                        /* the stream thread */
extern void NNS_SndArcGetFileID(FsFileId *out);
extern int FS_OpenFileFast(FsFile *file, FsFileId id);
extern void NNS_SndStrmInit(struct SndStrm *strm);
extern void Sound_SetFaderValue(SoundRamp *ramp, int value);
extern void Sound_RunStreamThread(void);

/* Sets up the stream players, their free nodes and the stream thread. */
void Sound_InitStreaming(int priority) {
    SoundStreamPlayer *player = gSoundStreamPlayers;
    int i;
    char *node;
    FsFileId fileId;
    FsFile file;

    NNS_FndInitList(gSoundStreamPendingRequests, 0);
    NNS_FndInitList(gSoundFreeStreamRequests, 0);
    node = (char *)gSoundStreamNodes;
    for (i = 0; i < STREAM_NODE_COUNT; i++, node += sizeof(SoundStreamNode)) {
        NNS_FndAppendListObject(gSoundFreeStreamRequests, node);
    }
    /* the sound archive is opened to see where it starts */
    NNS_SndArcGetFileID(&fileId);
    FS_InitFile(&file);
    FS_OpenFileFast(&file, fileId);
    for (i = 0; i < SOUND_HW_CHANNEL_COUNT; i++) {
        gSoundStreamChannelsUsed[i] = 0;
    }
    for (i = 0; i < SOUND_STREAM_PLAYER_COUNT; i++, player++) {
        player->playerNo = i;
        player->unk60 = player->unk64 = file.open.file.top; /* where it starts on the card */
        NNS_SndStrmInit((struct SndStrm *)player->strm);
        player->flags = 0;
        player->header = 0;
        player->cursors = 0;
        player->waveBuffer = 0;
        player->ringBuffer = 0;
        player->extraBuffer = 0;
        player->isReady = 0;
        Sound_SetFaderValue(&player->fade, 127);
        Sound_SetFaderValue(&player->volume, 127);
        Sound_SetFaderValue(&player->pan, 64);
    }
    FS_CloseFile(&file);
    data_0219cf88.unk0 = 0;
    OS_CreateThread(gSoundStreamThread, Sound_RunStreamThread, 0,
        data_0219cf88.stack + STREAM_STACK_SIZE, STREAM_STACK_SIZE, priority);
    OS_WakeupThreadDirect(gSoundStreamThread);
}
