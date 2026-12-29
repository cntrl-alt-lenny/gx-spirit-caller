#include "../game/sound_files.h"
#include "../game/sound_load.h"
#include "../game/sound.h"

/* Loads the items of an archive group into a request; wave archive items are passed over.
 * Returns 0 on failure. */
int Sound_LoadGroup(SoundLoadRequest *request, int groupNo, int flags) {
    SoundGroupInfo *group = NNS_SndArcGetGroupInfo(groupNo);
    SoundGroupItem *item;
    unsigned int i;

    if (group == 0) {
        return 0;
    }
    for (i = 0; i < group->count; i++) {
        item = &group->items[i];
        switch (item->type) {
        case SOUND_GROUP_SEQ:
            if (Sound_LoadSequence(request, item->number, flags) == 0) {
                return 0;
            }
            break;
        case SOUND_GROUP_SEQARC:
            if (Sound_LoadSequenceArchive(request, item->number, flags) == 0) {
                return 0;
            }
            break;
        case SOUND_GROUP_BANK:
            if (Sound_LoadBank(request, item->number, flags) == 0) {
                return 0;
            }
            break;
        case SOUND_GROUP_WAVEARC:
            break;
        }
    }
    return 1;
}
