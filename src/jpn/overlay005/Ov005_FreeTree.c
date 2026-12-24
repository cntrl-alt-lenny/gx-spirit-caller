#include "../game/ov005_local.h"

void Ov005_FreeTree(Tree *tree) {
    if (tree->file) {
        Task_Invoke(tree->file);
    }
    if (tree->states) {
        Task_InvokeLocked(tree->states);
    }
}
