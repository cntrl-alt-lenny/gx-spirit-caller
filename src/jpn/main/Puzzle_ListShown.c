/* The low half identifies the puzzle. The high half gates it by school level. */
#include "../game/save_io.h"
#include <nitro/mi.h>

typedef struct TreeItem {
    int unk0;
    int next;
    int unk8;
    int locked;
    int requirement;
    int unk14;
    int unk18;
} TreeItem;

typedef struct ItemTree {
    int unk0;
    unsigned int count;
    int unk8;
    TreeItem entries[1];
} ItemTree;

typedef struct State {
    char pad0[0x62];
    unsigned short level;
} State;

extern unsigned int data_02106714[];
extern State data_0210585c;

void Puzzle_ListShown(int *shown) {
    Save *save = &gSave;
    ItemTree *tree;
    int i;
    TreeItem *entry;
    int ready;
    int level;
    int id;
    int bit;
    int word;

    tree = File_Load(SAVE_GLOBALS.puzzle.path, 4, 0);
    Copy32(data_02106714, shown, sizeof(gSave.puzzlesShown));
    entry = tree->entries + 1;
    for (i = 1; i <= tree->count; i++) {
        id = (unsigned short)entry->requirement;
        level = (unsigned short)(entry->requirement >> 16);
        ready = 0;
        word = id >> 5;
        bit = 1 << (id & 31);
        if (entry->locked == 0) {
            if (save->puzzlesShown[word] & bit) {
                entry++;
                continue;
            }
            /* shown[word] as a byte offset: the indexed form does not match. */
            if (*(int *)((char *)shown + word * 4) & bit) {
                entry++;
                continue;
            }
            switch (level) {
            case 0:
                ready = 1;
                break;
            default:
                if (data_0210585c.level >= level + 1) {
                    ready = 1;
                }
                break;
            }
            if (ready == 1) {
                *(int *)((char *)shown + word * 4) |= bit;
            }
        }
        entry++;
    }
    Task_Invoke(tree);
}
