#include "../game/sound_load.h"
#include "../game/fs_file.h"
#include <nitro/mi.h>
#include <nnsys/fnd.h>
#include "../game/sound.h"


/* Sets up loading: the block list, the read slots and the requests. Without either path it sets
 * direct mode; vowPath is only tested. */
int Sound_InitLoadState(const char *path, const char *vowPath) {
    FsFile file;
    SoundReadSlot *slot = gSoundReadSlots;
    SoundLoadRequest *request = gSoundLoadRequests;
    int i;

    NNS_FndInitList(&gSoundArchiveBlocks, 0);
    gSoundLoadState.idCursor = 0;
    gSoundLoadState.blockCursor = 0;
    gSoundLoadState.requestFlags = 0;
    gSoundLoadState.isBusy = 0;
    gSoundLoadState.requestFlags = 0;
    if (path == 0 && vowPath == 0) {
        gSoundLoadState.isDirect = 1;
        for (i = 0; i < SOUND_READ_SLOT_COUNT; i++, slot++) {
            slot->romBase = 0;
            slot->owner = 0;
        }
        gSoundLoadState.romBase = 0;
    } else {
        gSoundLoadState.isDirect = 0;
        if (path != 0) {
            FS_InitFile(&file);
            FS_OpenFile(&file, path);
            for (i = SOUND_READ_SLOT_COUNT; i > 0; i--, slot++) {
                slot->romBase = file.open.file.top;    /* where the file starts on the card */
                slot->owner = 0;
            }
            gSoundLoadState.romBase = file.open.file.top;
            FS_CloseFile(&file);
        }
    }
    for (i = 0; i < SOUND_LOAD_REQUEST_COUNT; i++, request++) {
        MI_CpuFill8(request, 0, sizeof(SoundLoadRequest));
        request->soundId = 0;
        request->state = 0;
        request->unk0 = 0;
        request->bankWork = 0;
        request->unkc = 0;
    }
    return 1;
}
