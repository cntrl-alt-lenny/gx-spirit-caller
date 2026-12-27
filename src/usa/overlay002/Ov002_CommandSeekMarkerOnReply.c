#include "../game/ov002_command.h"

extern void Ov002_CommandSeekMarker(void);

/* Only seek the marker when the last answer matches. */
void Ov002_CommandSeekMarkerOnReply(void) {
    if (DUEL.dialogResult == COMMAND.b) {
        Ov002_CommandSeekMarker();
    }
    COMMAND_QUEUE.active = 0;
}
