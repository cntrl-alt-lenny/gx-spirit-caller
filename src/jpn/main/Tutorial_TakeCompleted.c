#include "../game/puzzle_path.h"
#include "../game/save.h"

/* Returns 1 once for each part of the tutorial, when it is complete. */
int Tutorial_TakeCompleted(int part) {
    int firstReport = 0;
    SavedCompletion *flags = SAVE_COMPLETION(tutorial);

    if (flags->complete & (1 << part)) {
        if (!(flags->said & (1 << part))) {
            firstReport = 1;
        }
    }
    if (firstReport) {
        gSave.tutorial.said |= 1 << part;
    }
    return firstReport;
}
