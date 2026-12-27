typedef struct {
    char           _pad[0x12];
    unsigned short flags;
} info_02034bd8_t;

extern info_02034bd8_t gSound;
extern void Sound_Shutdown(void);
extern int Sound_FadeOut(unsigned int id, int frames);
extern int func_02037328(void *self);

void func_02034bd8(int a) {
    if (!(gSound.flags & 0x8000)) {
        return;
    }
    if (a != 0 || func_02037328(0) == 0) {
        Sound_Shutdown();
        return;
    }
    Sound_FadeOut(0x08f00004, 0x10);
    gSound.flags |= 0x2000;
}
