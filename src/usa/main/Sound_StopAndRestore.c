struct SoundEntry;
extern void Sound_StopLinkedEntries(struct SoundEntry *entry, int frames);
extern void Sound_ResumeWaitingMusic(void);

/* Stops the entry at this address, then lets music that was set aside go on. */
void Sound_StopAndRestore(struct SoundEntry *entry, int frames) {
    if (entry == 0) return;
    Sound_StopLinkedEntries(entry, frames);
    Sound_ResumeWaitingMusic();
}
