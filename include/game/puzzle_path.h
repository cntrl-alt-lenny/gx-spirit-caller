#ifndef GAME_PUZZLE_PATH_H_
#define GAME_PUZZLE_PATH_H_

typedef struct {
    const char *path;
    unsigned int saveCount;
} PuzzleTreePath;
extern PuzzleTreePath gPuzzleTreeFile;

#endif
