#define SOUND_STATE_HEAD_ONLY           /* see SoundStateHead */
#include "../game/sound_state.h"

extern void Sound_InitEntry(SoundEntry *entry, int id, int index);    /* sets the entry up */
extern void Sound_DoNothing(void);
extern int Sound_UpdateCurrentMusicSlot(void);
extern int Sound_IsOtherEntryActive(SoundEntry *entry);

/* Starts music on one of the four channels; returns its entry or null, and notes the outcome in
 * gSound.playResult. If the music is playing already its entry is returned, but not for a negative
 * `id`. */
SoundEntry *Sound_SelectOrCreateMusicEntry(int id, int options, int fadeInFrames, int fadeOutFrames, int mode) {
    int original;
    int i;
    int mask;                   /* the channels that are not free, waiting, paused or set aside */
    int last;
    int slot;                   /* the channel to use: a free or a waiting one */
    int count;
    int waiting;                /* a channel whose music is not loaded yet */
    int key;
    int retried;
    SoundEntry *p;
    gSound.playResult=0;
    if (!(gSound.flags & SOUND_STATE_ENABLED)) return 0;
    if (mode & 0x20) options |= 0x600;
    original=id;
    if (id<0) id=-id;
    id=Sound_NormaliseSoundId(id);
    if (fadeOutFrames<0) fadeOutFrames=30;
    if (fadeInFrames<0) {
        fadeInFrames=30;
        if (gSound.currentMusic<0) fadeInFrames=0;
    }
    Sound_UpdateCurrentMusicSlot();
    key=id & ~SOUND_ID_EFFECT;
    retried=0;
    do {
        waiting=-1;
        count=0;
        last=waiting;
        slot=waiting;
        mask=count;
        for (i=0;i<SOUND_MUSIC_ENTRIES;i++) {
            SoundEntry *entry=gSound_MusicEntries[i];
            if (!entry) slot=i;
            else {
                if (entry->id==key
                    && !(entry->state
                         & (SOUND_PAUSED | SOUND_UNK_2 | SOUND_STOPPING | SOUND_SUSPENDED
                            | SOUND_WAITING))
                    && original>=0) {
                    gSound.playResult=0x80;
                    return entry;
                }
                if (entry->state & SOUND_WAITING) waiting=i;
                else if (!(entry->state & (SOUND_PAUSED | SOUND_UNK_2 | SOUND_SUSPENDED))) {
                    mask |= 1<<i;
                    last=i;
                    count++;
                }
            }
        }
        if (!(mode&0x20) && waiting>=0) slot=waiting;
        /* Fade out what is playing, and count again if that freed a channel. */
        if (!retried && mask && !(options&0x800) && !(mode&0x80)) {
            i=0;
            while(mask&15) {
                if(mask&1) {
                    Sound_StopLinkedEntries(gSound_MusicEntries[i],fadeOutFrames);
                    if (!gSound_MusicEntries[i]) mask|=0x8000;
                }
                i++;
                mask >>= 1;
            }
            if (mask) { retried=1; continue; }
        }
        break;
    } while(1);
    if(count>=2) last=gSound.currentMusic;
    if ((mode&0x40) && slot>=0) goto create_slot;
    if(slot>=0 && last<0) goto load_slot;
select_slot:
    if(gSound.currentMusic<0) slot=0;
    else {
        if(options&0x2000) {
            if(slot>=0) goto load_slot;
            options &= ~0x2000;
        }
        if(slot<0) return 0;
    }
create_slot:
    /* Enter the music without loading it. */
    if(!(mode&1)) return 0;
    p=&gSoundEntries[slot];
    Sound_InitEntry(p,key,key);
    p->state=SOUND_WAITING;
    p->slot=(signed char)slot;
    p->fadeFrames=fadeInFrames;
    gSound.currentMusic=slot;
    p->options=options;
    p->channel=slot;
    p->number=(signed char)slot;
    gSound_MusicEntries[slot]=p;
    Sound_DoNothing();
    gSound.playResult=2;
    return p;
load_slot:
    p=Sound_PreparePlaybackEntry(key,slot|0x8000,fadeInFrames,options);
    if(!p) {
        if(!(options&0x800)) {
            if(Sound_IsOtherEntryActive(0)) {
                options &= ~0x2000;
                goto select_slot;
            }
        }
        return 0;
    }
    gSound.currentMusic=slot;
    gSound_MusicEntries[slot]=p;
    gSound.playResult=1;
    return p;
}
