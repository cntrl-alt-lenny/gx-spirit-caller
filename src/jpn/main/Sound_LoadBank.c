#include <nnsys/snd_arc_info.h>
#include "../game/sound.h"

/* Loads a bank and its wave archives into a request. Returns 0 on failure. */
int Sound_LoadBank(SoundLoadRequest *request, int bankNo, int flags) {
    SoundBankInfo *bankInfo = NNS_SndArcGetBankInfo(bankNo);

    if (bankInfo == 0) {
        return 0;
    }
    if (Sound_LoadArchiveFile(bankInfo->fileId, SOUND_BLOCK_TYPE_BANK, flags) == 0) {
        return 0;
    }
    return Sound_LoadBankWaveArchives(request, bankNo, flags);
}
