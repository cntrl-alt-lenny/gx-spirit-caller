#include "../game/sprite_list.h"

/* Unpack the animations from the file. */
struct G2dBinaryFile;
struct AnimationBank;
extern int G2d_UnpackAnimationBank(struct G2dBinaryFile *file, struct AnimationBank **bank);

void *SpriteFile_LoadAnimations(AnimationBank **bank, char *path) {
    void *file = SpriteFile_Load(path);

    if (file != 0) {
        if (G2d_UnpackAnimationBank(file, bank) != 0) {
            return file;
        }
        Task_InvokeLocked(file);
    }
    return 0;
}
