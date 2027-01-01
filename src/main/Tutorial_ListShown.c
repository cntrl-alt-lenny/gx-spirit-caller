#include "game/card_data.h"
#include "game/deck.h"
#include "game/ov005_core.h"
#include "game/save_io.h"
#include <nitro/mi.h>

/* In the tutorial the lower half of TreeItem.group is a condition: a card, from this number on, that
 * the player must have obtained (Card_WasObtained), or one of the values below. */
#define FIRST_CARD 4000
enum {
    NEEDS_NOTHING, NEEDS_CHAPTER_7, NEEDS_CHAPTER_24, NEEDS_GAME_CLEARED, NEEDS_CHAPTER_40
};

/* words[word], as a byte offset: the plain form does not match. */
#define WORD(words, word) (*(int *)((char *)(words) + (word) * 4))
/* gSave.tutorialShown[word] and gSave.tutorialRead: it only matches when the offset of the array is
 * added last. */
#define SAVE_OFFSET(member) ((u32)&((Save *)0)->member)
#define SAVED_SHOWN(word) (*(u32 *)((u32)&gSave + (word) * 4 + SAVE_OFFSET(tutorialShown)))
#define SAVED_READ ((void *)((u32)&gSave + SAVE_OFFSET(tutorialRead)))

/* Fills in which items of the tutorial are in its list: those of the saved game and the new ones,
 * whose condition is met now. A new item brings its headings with it, and all of them count as not
 * read. Read may be 0 only when nothing new can come. */
void Tutorial_ListShown(u32 *shown, u32 *read) {
    TreeFile *tree;
    TreeItem *items;
    TreeItem *item;
    int i;
    int word;
    int ready;
    int condition;
    int parent;

    tree = File_Load(SAVE_GLOBALS.tutorial, 4, 0);
    items = &tree->root;
    Copy32(gSave.tutorialShown, shown, sizeof(gSave.tutorialShown));
    if (read != 0) {
        Copy32(SAVED_READ, read, sizeof(gSave.tutorialRead));
    }
    item = items + 1;
    for (i = 1; i <= (u32)tree->count; i++) {
        word = i >> 5;
        condition = (u16)item->group;
        ready = 0;
        if (SAVED_SHOWN(word) & (1 << (i & 31))) {
            item++;
            continue;
        }
        if (WORD(shown, word) & (1 << (i & 31))) {
            item++;
            continue;
        }
        if (item->children == 0) {
            if (condition >= FIRST_CARD) {
                if (Card_HasMark(condition, CARD_MARK_OBTAINED) != 0) {
                    ready = 1;
                }
            } else {
                switch (condition) {
                case NEEDS_NOTHING:
                    ready = 1;
                    break;
                case NEEDS_CHAPTER_7:
                    if ((u32)gSave.system.chapter >= 7) {
                        ready = 1;
                    }
                    break;
                case NEEDS_CHAPTER_24:
                    if ((u32)gSave.system.chapter >= 24) {
                        ready = 1;
                    }
                    break;
                case NEEDS_GAME_CLEARED:
                    if (Save_IsGameCleared() == 1) {
                        ready = 1;
                    }
                    break;
                case NEEDS_CHAPTER_40:
                    if ((u32)gSave.system.chapter >= 40) {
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
            parent = item->parent;
            WORD(shown, word) |= 1 << (i & 31);
            WORD(read, word) &= ~(1 << (i & 31));
            while (parent != 0) {
                word = parent >> 5;
                WORD(shown, word) |= 1 << (parent & 31);
                WORD(read, word) &= ~(1 << (parent & 31));
                parent = items[parent].parent;
            }
        }
        item++;
    }
    Memory_Free(tree);
}
