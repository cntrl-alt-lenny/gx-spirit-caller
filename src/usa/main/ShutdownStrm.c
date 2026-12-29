#include "../game/sequence_player.h"
#include "../game/sound_capture.h"
#include <nnsys/fnd.h>
#include "../game/library_objects.h"

extern FndList gSndStrmList;

/* Undoes NNS_SndStrmSetup for a stream that does not play. */
void ShutdownStrm(SndStrm *strm) {
    NNS_SndFreeAlarm(strm->alarmNo);
    NNS_FndRemoveListObject(&gSndStrmList, strm);
    strm->flags &= ~SND_STRM_SET_UP;
}
