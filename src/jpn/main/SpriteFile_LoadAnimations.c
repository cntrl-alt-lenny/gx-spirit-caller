#include "../game/sprite_list.h"

/* Unpack the animations from the file. */
extern int func_0207e458(void *file, AnimationBank **bank);

void *SpriteFile_LoadAnimations(AnimationBank **bank, char *path) {
    void *file = SpriteFile_Load(path);

    if (file != 0) {
        if (func_0207e458(file, bank) != 0) {
            return file;
        }
        Task_InvokeLocked(file);
    }
    return 0;
}
