#include "game/types.h"

/* The flags are gSave.puzzlesComplete and puzzlesCompleteSaid. The original reads them from one label
 * inside gSave and writes them through another. */
typedef struct {
    u16 complete : 4, said : 4, : 8;
} CompletionFlags;
extern struct {
    char pad00[0xd2];
    CompletionFlags puzzles;
} data_0210673c;
extern CompletionFlags gSave_PuzzleCompletionFlags;

/* Returns 1 once for each difficulty, when all its duel puzzles are solved. */
int Puzzle_TakeCompleted(int difficulty) {
    int firstReport = 0;

    if (data_0210673c.puzzles.complete & (1 << difficulty)) {
        if (!(data_0210673c.puzzles.said & (1 << difficulty))) {
            firstReport = 1;
        }
    }
    if (firstReport) {
        gSave_PuzzleCompletionFlags.said |= 1 << difficulty;
    }
    return firstReport;
}
