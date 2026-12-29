#include "../../game/data_strings.h"

/* The path of the tree of duel puzzles, which Ov010_InitPuzzles and Puzzle_ListShown load, and a
 * counter that has nothing to do with it: Save_Write gives each save the next number from it. */
#include "../../game/save_io.h"

PuzzlePathAndSequence gPuzzleTreeFile = { gPuzzleTreePath, 1000000000u };
