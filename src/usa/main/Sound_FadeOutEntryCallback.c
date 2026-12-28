/* Sound_FadeOutEntryCallback: minimal pass-through thunk to Sound_StopAndRestore. */

struct SoundEntry;
extern void Sound_StopAndRestore(struct SoundEntry *entry, int frames);

void Sound_FadeOutEntryCallback(void *p, int arg1) {
    Sound_StopAndRestore(p, arg1);
}
