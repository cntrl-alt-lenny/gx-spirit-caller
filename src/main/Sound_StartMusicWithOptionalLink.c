#include "game/sound_playback.h"
#include "game/sound_state.h"

/* Starts a piece of music and, if it has a linked piece (linkedMusic >= 0 and no SOUND_LOAD_NOW in
 * the options), that one too; the two entries point at each other. Returns the link entry if
 * there is one, else the entry of the music; null when either could not start. */
SoundEntry *Sound_StartMusicWithOptionalLink(int music, int linkedMusic, int options,
    int fadeInFrames, int fadeOutFrames, int mode) {
    int flags;
    SoundEntry *linkEntry;
    int link;
    SoundEntry *entry;

    if (!(gSound.flags & SOUND_STATE_RUNNING)) {
        return 0;
    }
    if (linkedMusic >= 0 && !(options & SOUND_LOAD_NOW)) {
        link = 1;
    } else {
        link = 0;
    }
    flags = mode;
    if (link && gSound.currentMusic >= 0) {
        flags |= SOUND_MODE_QUEUE;
    }
    /* If the current music is a linked piece, the piece that it belongs to stops at once, and the
     * two are no longer linked. */
    if (gSound.currentMusic >= 0) {
        linkEntry = gSound_MusicEntries[gSound.currentMusic];
        if ((linkEntry->flags & SOUND_IS_LINK) && linkEntry->link != 0) {
            Sound_StopLinkedEntries(linkEntry->link, -1);
            linkEntry->link = 0;
        }
    }
    entry = Sound_SelectOrCreateMusicEntry(music, options, fadeInFrames, fadeOutFrames, flags);
    if (!entry) {
        return 0;
    }
    if (link && !(gSound.playResult & SOUND_PLAY_ALREADY)) {
        linkEntry = Sound_SelectOrCreateMusicEntry(-linkedMusic, SOUND_LINKED_MUSIC_OPTIONS,
            fadeInFrames, fadeOutFrames, SOUND_MODE_NEW_CHANNEL | SOUND_MODE_KEEP_PLAYING);
        if (!linkEntry) {
            return linkEntry;
        }
        entry->flags |= SOUND_HAS_LINK;
        entry->link = linkEntry;
        linkEntry->flags |= SOUND_IS_LINK;
        linkEntry->link = entry;
        return linkEntry;
    }
    return entry;
}
