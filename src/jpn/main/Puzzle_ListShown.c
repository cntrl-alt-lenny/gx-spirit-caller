#include "../game/ov005_core.h"
#include "../game/save_io.h"
#include <nitro/mi.h>

/* shown[word], as a byte offset: the plain form does not match. */
#define SHOWN(word) (*(int *)((char *)shown + (word) * 4))

/* The compiler needs a byte pointer here to keep the original level load and registers. */
#define PLAYER_LEVEL (*(u16 *)((u8 *)(u32)&gSave.bytes[0x9f0] + (SAVE_OFFSET(level) - 0x9f0)))

/* Fills in which duel puzzles are in the list: those of the saved game, and those for which the
 * player's level is high enough now. TreeItem.group has the number of the puzzle in its lower half
 * and one less than the level it needs in the upper one; with 0 it needs none. */
void Puzzle_ListShown(u32 *shown) {
    Save *save = &gSave;
    TreeFile *tree;
    int i;
    TreeItem *item;
    int ready;
    int level;
    int puzzle;
    int bit;
    int word;

    tree = File_Load(SAVE_GLOBALS.file.puzzlePath, 4, 0);
    Copy32(gSave.puzzlesShown, shown, sizeof(gSave.puzzlesShown));
    item = &tree->root + 1;
    for (i = 1; i <= (u32)tree->count; i++) {
        puzzle = (u16)item->group;
        level = (u16)(item->group >> 16);
        ready = 0;
        word = puzzle >> 5;
        bit = 1 << (puzzle & 31);
        if (item->children == 0) {
            if (save->puzzlesShown[word] & bit) {
                item++;
                continue;
            }
            if (SHOWN(word) & bit) {
                item++;
                continue;
            }
            switch (level) {
            case 0:
                ready = 1;
                break;
            default:
                if (PLAYER_LEVEL >= level + 1) {
                    ready = 1;
                }
                break;
            }
            if (ready == 1) {
                SHOWN(word) |= bit;
            }
        }
        item++;
    }
    Memory_Free(tree);
}
