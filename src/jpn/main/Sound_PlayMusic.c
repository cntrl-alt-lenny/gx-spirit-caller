extern int func_02037328(int a, int x);
struct SoundEntry;
extern struct SoundEntry *Sound_StartMusicWithOptionalLink(int music, int other, int flags,
        int value, int fade, int options);

struct SoundEntry *Sound_PlayMusic(int music, int flags, int value, int fade) {
    return Sound_StartMusicWithOptionalLink(music, func_02037328(music, -1), flags, value, fade, 1);
}
