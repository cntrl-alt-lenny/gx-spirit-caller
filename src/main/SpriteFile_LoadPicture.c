#include "game/sprite_list.h"

/* Unpack the picture from the file. */
extern int func_0207e6f0(void *container, void **out);

void *SpriteFile_LoadPicture(void **picture, char *path) {
    void *file = SpriteFile_Load(path);

    if (file != 0) {
        if (func_0207e6f0(file, picture) != 0) {
            return file;
        }
        Task_InvokeLocked(file);
    }
    return 0;
}
