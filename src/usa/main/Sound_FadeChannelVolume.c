#include "../game/sound.h"

extern int Sound_StartShortRamp(SoundShortRamp *ramp, int target, unsigned short frames);
struct SndHandle;                   /* game/library_objects.h: the handle of an entry */
extern void Snd_SetHandleTrackVolume(struct SndHandle *handle, int trackMask, int volume);

/* Ramps the volume of tracks of a sequence in one of the first four entries. trackMask below
 * 0x10000 is the number of one track; from 0x10000 on, its low 16 bits are a mask of tracks. */
int Sound_FadeChannelVolume(int id, unsigned int trackMask, int volume, unsigned short frames) {
    SoundEntry *entry;
    SoundTrackRamps *ramps;
    int left;
    SoundShortRamp *ramp;

    entry = Sound_FindEntry(id);

    if (entry == 0 || entry->number >= 4 || SOUND_ID_KIND(entry->id) != SOUND_KIND_SEQ) {
        return 0;
    }
    ramps = &gSoundTrackFades[entry->number];
    if (trackMask < 0x10000) {
        trackMask = 1 << trackMask;
    }
    trackMask = (unsigned short)trackMask;
    ramps->activeMask |= trackMask;
    left = trackMask;
    if (left != 0) {
        ramp = ramps->track;
        do {
            if (left & 1) {
                Sound_StartShortRamp(ramp, volume, frames);
            }
            left >>= 1;
            ramp++;
        } while (left != 0);
    }
    if (!(entry->flags & (SOUND_ENTRY_NOT_STARTED | 0x2000)) && frames == 0) {
        Snd_SetHandleTrackVolume((struct SndHandle *)&entry->handle, (unsigned short)trackMask,
            volume);
        ramps->activeMask &= ~trackMask;
    }
    return 1;
}
