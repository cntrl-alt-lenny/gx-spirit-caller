#include "game/puzzle_path.h"
#include "game/puzzle_paths.h"

/* The path of the puzzle's file, as an int. */
int Puzzle_GetFile(int puzzle) {
    return (int)gPuzzleFilePaths[puzzle];
}
