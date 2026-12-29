#include "../game/ov005_local.h"

/* Makes a tree file with items 1 to count below the root and gives it to the tree. The caller has
 * to free it. */
TreeFile *Ov005_MakeFlatTree(Tree *tree, int count) {
    int size = (count + 1) * sizeof(TreeItem) + 0xc;       /* tag, count and size */
    TreeFile *file = Memory_AllocForGroup(size, 4, 0);
    TreeItem *item;
    int i;

    if (file) {
        Fill32(0, file, size);
        file->tag[0] = 'I';
        file->tag[1] = 'T';
        file->tag[2] = 'T';
        file->tag[3] = 'M';
        file->count = count;
        file->size = size;
        Ov005_SetTreeFile(tree, file);
        file->root.id = 0;
        file->root.parent = 0;
        file->root.next = 0;
        file->root.children = count;
        file->root.group = -1;
        file->root.value = 0;
        file->root.unk18 = 0;
        item = file->items;
        for (i = 1; i <= count; i++, item++) {
            item->id = i;
            item->parent = 0;
            item->next = i % count + 1;
            item->children = 0;
            item->group = 0;
            item->value = 0;
            item->unk18 = 0;
        }
    }
    return file;
}
