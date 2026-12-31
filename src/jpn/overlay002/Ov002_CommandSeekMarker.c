#include "../game/ov002_command.h"

extern void Ov002_SeekMarkerStub(void);
extern void Ov002_AdvanceStoredCommandStub(void);

/* Ov002_IsAtEndOfStoredCommandsStub always returns 1, so the search for the marker never runs. */
void Ov002_CommandSeekMarker(void) {
    u16 marker = COMMAND.a;

    Ov002_SeekMarkerStub();
    while (Ov002_IsAtEndOfStoredCommandsStub() == 0) {
        Ov002Command *entry;
        Ov002_AdvanceStoredCommandStub();
        entry = Ov002_GetStoredCommandStub();
        if (entry->p == DUEL_CMD_MARKER) {
            entry = Ov002_GetStoredCommandStub();
            if (marker == entry->a) {
                COMMAND_QUEUE.active = 0;
                return;
            }
        }
    }
    Ov002_SeekMarkerStub();
    COMMAND_QUEUE.active = 0;
}
