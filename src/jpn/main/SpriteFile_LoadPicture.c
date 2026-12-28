#include "../game/sprite_list.h"

/* Unpack the picture from the file. */
struct G2dBinaryFile;
extern int G2d_UnpackPictureBlock(struct G2dBinaryFile *container, void **out);

void *SpriteFile_LoadPicture(void **picture, char *path) {
    void *file = SpriteFile_Load(path);

    if (file != 0) {
        if (G2d_UnpackPictureBlock(file, picture) != 0) {
            return file;
        }
        Task_InvokeLocked(file);
    }
    return 0;
}
