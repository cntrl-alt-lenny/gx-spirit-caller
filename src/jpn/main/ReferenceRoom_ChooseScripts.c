#include "../game/system_calls.h"

extern int ReferenceRoom_IsOpen(void);
extern int Tutorial_UpdateShown(void);
extern int Puzzle_UpdateShown(void);
extern int Tutorial_TakeCompleted(int part);
extern int Puzzle_TakeCompleted(int difficulty);

/* The scripts to run, as REFERENCE_ bits. Mode 0 is the arrival: are there new items? Mode 1 is
 * when the player leaves: which completed sets have not been reported yet? */
u32 ReferenceRoom_ChooseScripts(int mode) {
    SavedSystem *system = SAVED_SYSTEM();
    u32 scripts = 0;
    int i;

    switch (mode) {
    case 0:
        if (ReferenceRoom_IsOpen() == 0) {
            scripts |= REFERENCE_CLOSED;
        } else {
            if (system->referenceRoomSeen == 0) {
                system->referenceRoomSeen = 1;
                scripts |= REFERENCE_FIRST_VISIT;
            } else {
                if (Tutorial_UpdateShown() != 0) {
                    scripts |= REFERENCE_NEW_TUTORIAL;
                }
                if (Puzzle_UpdateShown() != 0) {
                    scripts |= REFERENCE_NEW_PUZZLE;
                }
            }
            if (scripts == 0) {
                scripts |= REFERENCE_NOTHING_NEW;
            }
        }
        break;
    case 1:
        if (ReferenceRoom_IsOpen() != 0) {
            for (i = 0; i < 3; i++) {
                scripts |= Tutorial_TakeCompleted(i) << (i + 15);   /* REFERENCE_TUTORIAL_DONE */
            }
            for (i = 0; i < 3; i++) {
                scripts |= Puzzle_TakeCompleted(i) << (i + 18);     /* REFERENCE_PUZZLE_DONE */
            }
            scripts |= REFERENCE_LEAVE;
        }
        break;
    }
    return scripts;
}
