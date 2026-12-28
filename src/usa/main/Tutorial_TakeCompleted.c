#include "game/types.h"

/* The flags are gSave.tutorialComplete and tutorialCompleteSaid. The original reads them from one
 * label inside gSave and writes them through another. */
typedef struct {
    u16 complete : 4, said : 4, : 8;
} CompletionFlags;
extern struct {
    char pad00[0xd0];
    CompletionFlags tutorial;
} data_0210665c;
extern CompletionFlags gSave_TutorialCompleteBits;

/* Returns 1 once for each part of the tutorial, when it is complete. */
int Tutorial_TakeCompleted(int part) {
    int firstReport = 0;

    if (data_0210665c.tutorial.complete & (1 << part)) {
        if (!(data_0210665c.tutorial.said & (1 << part))) {
            firstReport = 1;
        }
    }
    if (firstReport) {
        gSave_TutorialCompleteBits.said |= 1 << part;
    }
    return firstReport;
}
