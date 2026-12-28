struct SoundStreamPlayer;
extern void Sound_StopStream(struct SoundStreamPlayer *player, int fadeFrames);

void Sound_StopEntryStream(struct SoundStreamPlayer **p, int fadeFrames) {
    struct SoundStreamPlayer *t = *p;
    if (t == 0) return;
    Sound_StopStream(t, fadeFrames);
}
