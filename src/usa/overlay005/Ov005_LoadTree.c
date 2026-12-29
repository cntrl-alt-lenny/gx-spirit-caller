#include "../game/ov005_local.h"

void Ov005_LoadTree(Tree *tree, const char *path) {
    if (tree->file) {
        Memory_Free(tree->file);
    }
    tree->file = File_Load(path, 4, 0);
    Ov005_SetTreeFile(tree, tree->file);
}
