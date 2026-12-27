#include "../game/sprite_list.h"

void *SpriteFile_Load(char *path) {
    return File_Load(path, 4, 0);
}
