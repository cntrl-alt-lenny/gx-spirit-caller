#include "../game/ov005_local.h"

void Ov005_FreeTree(Tree *tree) {
    if (tree->file) {
        Memory_Free(tree->file);
    }
    if (tree->states) {
        Memory_FreeBlock(tree->states);
    }
}
