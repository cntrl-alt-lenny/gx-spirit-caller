#include "../game/puzzle_path.h"
#include "../game/puzzle_paths.h"

/* Puzzle_GetFile: word-lookup `data[arg]`. */

int Puzzle_GetFile(int puzzle) {
    return (int)gPuzzleFilePaths[puzzle];
}
