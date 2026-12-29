#include "../game/ov005_local.h"

/* It clears gOv005_Tree, whatever the parameter is; all callers pass that one. */
void Ov005_ClearGlobalTreeAndResetFields(Tree *tree) {
    Fill32(0, &gOv005_Tree, sizeof(Tree));
    tree->changed = 1;
    tree->file = 0;
}
