extern int func_02037328(int a, int x);
extern int func_02037730(int music, int other, int flags, int value, int fade, int options);

int Sound_PlayMusic(int music, int flags, int value, int fade) {
    return func_02037730(music, func_02037328(music, -1), flags, value, fade, 1);
}
