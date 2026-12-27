/* New items also reveal their linked entries and clear their read marks. */
#include "../game/save_io.h"
#include <nitro/mi.h>

typedef struct TreeItem {
    int unk0;
    int next;
    int unk8;
    int locked;
    unsigned int requirement;
    int unk14;
    int unk18;
} TreeItem;

typedef struct ItemTree {
    int unk0;
    unsigned int count;
    int unk8;
    TreeItem entries[1];
} ItemTree;



extern unsigned int data_021066d4[];
extern int Card_HasMark(int id, int bit);
extern unsigned int Save_IsGameCleared(void);

void Tutorial_ListShown(int *shown, int *read) {
    ItemTree *tree;
    TreeItem *base;
    TreeItem *entry;
    int i;
    int word;
    int ready;
    int requirement;
    int next;

    tree = File_Load(SAVE_GLOBALS.tutorial, 4, 0);
    base = tree->entries;
    Copy32(data_021066d4, shown, sizeof(gSave.tutorialShown));
    if (read != 0) {
        Copy32((void *)((u32)&gSave + 0x1888), read, sizeof(gSave.tutorialRead));
    }
    entry = base + 1;
    for (i = 1; i <= tree->count; i++) {
        word = i >> 5;
        requirement = (unsigned short)entry->requirement;
        ready = 0;
        /* The word offset must come before the offset of Save.tutorialShown to match. */
        if (*(u32 *)((u32)&gSave + word * 4 + 0x1868) & (1 << (i & 31))) {
            entry++;
            continue;
        }
        if (*(int *)((char *)shown + word * 4) & (1 << (i & 31))) {
            entry++;
            continue;
        }
        if (entry->locked == 0) {
            if (requirement >= 4000) {
                if (Card_HasMark(requirement, 0) != 0) {
                    ready = 1;
                }
            } else {
                switch (requirement) {
                case 0:
                    ready = 1;
                    break;
                case 1:
                    if (gSave.chapter >= 7) {
                        ready = 1;
                    }
                    break;
                case 2:
                    if (gSave.chapter >= 24) {
                        ready = 1;
                    }
                    break;
                case 3:
                    if (Save_IsGameCleared() == 1) {
                        ready = 1;
                    }
                    break;
                case 4:
                    if (gSave.chapter >= 40) {
                        ready = 1;
                    }
                    break;
                default:
                    ready = 1;
                    break;
                }
            }
        }
        if (ready == 1) {
            next = entry->next;
            *(int *)((char *)shown + word * 4) |= 1 << (i & 31);
            *(int *)((char *)read + word * 4) &= ~(1 << (i & 31));
            while (next != 0) {
                word = next >> 5;
                *(int *)((char *)shown + word * 4) |= 1 << (next & 31);
                *(int *)((char *)read + word * 4) &= ~(1 << (next & 31));
                next = base[next].next;
            }
        }
        entry++;
    }
    Task_Invoke(tree);
}
