#ifndef GAME_SAVE_LABELS_H_
#define GAME_SAVE_LABELS_H_

#include "scene2d.h"
#include "puzzle_path.h"

/* Save_Read and Save_Write need unsized arrays to keep the original base loads. */
#ifdef GAME_SAVE_WORDS_H_
#define SAVE_LABEL_COUNT 1
#else
#define SAVE_LABEL_COUNT
#endif

/* Save_CheckBackup defines the first four words separately, followed by the save.
 * Only the first word belongs to each label. The other fields follow in separate objects. */
typedef struct {
    int error, damaged, slot;
    Save data;
} SaveFields;
typedef struct {
    int sleepDisabled;
    SaveFields fields[];
} SaveState;
extern SaveState gSaveState[SAVE_LABEL_COUNT];
#define SAVE_STATE gSaveState[0].fields[0]

/* The two words after lastMet belong to gPuzzleTreeFile. */
typedef struct {
    PuzzlePathAndSequence file;
    const char *tutorial;
} SavePaths;
typedef struct {
    u32 lastMet;
    SavePaths paths[];
} SaveGlobals;
extern SaveGlobals gSaveGlobals[SAVE_LABEL_COUNT];
#define SAVE_GLOBALS gSaveGlobals[0].paths[0]

#endif
