#include "game/sound_load.h"
#include "game/sound.h"

extern unsigned int Sound_NormaliseSoundId(unsigned int soundNo);

/* Makes and fills the load request of a sound. With SOUND_LOAD_NOW new blocks are read here, but
 * one queued before may still be waiting. Returns 0 on failure. player is used for streams only. */
SoundLoadRequest *Sound_PrepareSoundResources(int soundNo, int flags, int player) {
    SoundDef *def;
    SoundLoadRequest *request;
    int ok;

    if (gSoundLoadState.isDirect) {
        flags |= SOUND_LOAD_UNK_80;
        flags |= SOUND_LOAD_NOW;
    }
    def = &gSoundDefs[(unsigned short)soundNo];
    soundNo = Sound_NormaliseSoundId(soundNo);   /* now the built sound number */
    request = Sound_AcquireDataSlot(soundNo, flags);
    if (request) {
        Sound_SelectBlockSlot(request, -1, soundNo);
        ok = 0;
        switch (SOUND_ID_KIND((unsigned int)soundNo)) {
        case SOUND_KIND_SEQUENCE:
            ok = Sound_LoadSequence(request, def->number, flags);
            break;
        case SOUND_KIND_BANK:
            ok = Sound_LoadBank(request, def->number, flags);
            break;
        case SOUND_KIND_STREAM:
            ok = Sound_LoadStreamHeader(Sound_GetStream(player), (unsigned short)soundNo, flags);
            break;
        case SOUND_KIND_SEQUENCE_ARCHIVE:
            ok = 1;
            break;
        case SOUND_KIND_GROUP:
            ok = Sound_LoadGroup(request, def->number, flags);
            break;
        case SOUND_KIND_SEQUENCE_ARCHIVE_3:
        case 11:            /* loaded in the same way; nothing else names this kind */
            ok = Sound_LoadSequenceArchive(request, def->number, flags);
            if (ok) {
                ok = Sound_LoadBank(request, def->bankNo, flags);
            }
            break;
        }
        if (ok && (flags & SOUND_LOAD_NOW)) {
            if (Sound_LoadInstrumentWaves(request, flags) <= 0) {
                ok = 0;
            }
        }
        if (ok) {
            Sound_SetLoadRequest(request, soundNo, flags);
        } else {
            Sound_ReleaseArchiveBlocks(request);
            request = 0;
        }
    }
    gSoundLoadState.idCursor = 0;
    gSoundLoadState.blockCursor = 0;
    return request;
}
