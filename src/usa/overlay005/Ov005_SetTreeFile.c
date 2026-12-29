#include "../game/ov005_local.h"

/* All items start without a state, so they are not shown yet. */
void Ov005_SetTreeFile(Tree *tree, TreeFile *file) {
    int states;

    tree->header = file;
    tree->items = &file->root;
    tree->end = (char *)file + tree->header->size;
    tree->states = Memory_AllocForGroup((Ov005_GetTreeItemCount(tree) + 1) * 2, 4, 0);
    states = Ov005_GetTreeItemCount(tree) + 1;
    MIi_CpuClear16(0, tree->states, states * 2);
}
