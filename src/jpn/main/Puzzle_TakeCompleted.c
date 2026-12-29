#include "../game/puzzle_path.h"
#include "../game/save.h"

/* Returns 1 once for each difficulty, when all its duel puzzles are solved. */
int Puzzle_TakeCompleted(int difficulty) {
    int firstReport = 0;
    SavedCompletion *flags = SAVE_COMPLETION(puzzles);

    if (flags->complete & (1 << difficulty)) {
        if (!(flags->said & (1 << difficulty))) {
            firstReport = 1;
        }
    }
    if (firstReport) {
        gSave.puzzles.said |= 1 << difficulty;
    }
    return firstReport;
}
