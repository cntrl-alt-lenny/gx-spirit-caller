/* Puzzle_GetFile: word-lookup `data[arg]`. */

extern int gPuzzleFilePaths[];

int Puzzle_GetFile(int puzzle) {
    return gPuzzleFilePaths[puzzle];
}
