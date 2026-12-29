#include "../game/file_io.h"
#include "../game/object_model.h"

int Object3d_CheckFileFits(const char *path) {
    return File_FitsMemory(path, (int)~3);
}
