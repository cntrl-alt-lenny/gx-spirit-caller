#ifndef GAME_PUZZLE_PATH_H_
#define GAME_PUZZLE_PATH_H_

#include "game/types.h"

typedef struct {
    const char *path;
    unsigned int saveCount;
} PuzzleTreePath;
extern PuzzleTreePath gPuzzleTreeFile;

extern int Puzzle_GetFile(int puzzle);
extern void Puzzle_ListShown(u32 *shown);
extern int Puzzle_TakeCompleted(int difficulty);
extern int Puzzle_UpdateShown(void);
extern void Tutorial_ListShown(u32 *shown, u32 *read);
extern int Tutorial_TakeCompleted(int part);
extern int Tutorial_UpdateShown(void);

#endif
