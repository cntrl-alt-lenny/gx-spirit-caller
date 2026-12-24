#include "../game/ov003_core.h"

/* The four files of a sprite set, from the path without its ending. */
void Ov003_WriteSpritePaths(SpriteFiles *files, char *path) {
    OS_SPrintf(files->ncer, gOv003_NcerFormat, path);
    OS_SPrintf(files->nanr, gOv003_NanrFormat, path);
    OS_SPrintf(files->ncgr, gOv003_NcgrFormat, path);
    OS_SPrintf(files->nclr, gOv003_NclrFormat, path);
}
