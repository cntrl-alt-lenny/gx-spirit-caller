#include "../game/sound_playback.h"
#include "../game/sound_state.h"

SoundEntry *Sound_StartMusicWithOptionalLink(int a, int b, int c, int d, int e, int f) {
    int flags;
    SoundEntry *q;
    int link;
    SoundEntry *p;
    if (!(gSound.flags & SOUND_STATE_RUNNING)) {
        return 0;
    }
    if (b >= 0 && !(c & 0x8000)) {
        link = 1;
    } else {
        link = 0;
    }
    flags = f;
    if (link && gSound.currentMusic >= 0) {
        flags |= 0x40;
    }
    if (gSound.currentMusic >= 0) {
        q = gSound_MusicEntries[gSound.currentMusic];
        if ((q->state & SOUND_IS_LINK) && q->link != 0) {
            Sound_StopLinkedEntries(q->link, -1);
            q->link = 0;
        }
    }
    p = Sound_SelectOrCreateMusicEntry(a, c, d, e, flags);
    if (!p) {
        return 0;
    }
    if (link && !(gSound.playResult & 0x80)) {
        q = Sound_SelectOrCreateMusicEntry(-b, 0x2601, d, e, 0xa0);
        if (!q) {
            return q;
        }
        p->state |= SOUND_HAS_LINK;
        p->link = q;
        q->state |= SOUND_IS_LINK;
        q->link = p;
        return q;
    }
    return p;
}
