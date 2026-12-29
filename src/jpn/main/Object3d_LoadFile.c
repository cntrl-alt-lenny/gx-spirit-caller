#include "../game/object_model.h"
#include "../game/scene2d.h"

void *Object3d_LoadFile(const char *path) {
    void *file = File_Load(path, -4, 0);

    if (file == 0) {
        return 0;
    }
    return file;
}
