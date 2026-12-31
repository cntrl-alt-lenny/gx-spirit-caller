#include "../game/sound_stream.h"
#include <nnsys/fnd.h>
#include "../game/sound.h"

SoundStreamNode *Sound_TakeFreeStreamRequest(void) {
    SoundStreamNode *r = NNS_FndGetNextListObject(&gSoundFreeStreamRequests, 0);
    if (r != 0) {
        NNS_FndRemoveListObject(&gSoundFreeStreamRequests, r);
    }
    return r;
}
