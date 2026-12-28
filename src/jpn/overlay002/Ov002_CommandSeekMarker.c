#include "../game/ov002_command.h"

extern void Ov002_SeekMarkerStub(void);
extern int Ov002_IsAtEndOfStoredCommandsStub(void);
extern void Ov002_AdvanceStoredCommandStub(void);
extern Ov002Command *Ov002_GetStoredCommandStub(void);

/* The first test always succeeds in EUR, skipping the marker search. */
void Ov002_CommandSeekMarker(void) {
    u16 marker = COMMAND.a;

    Ov002_SeekMarkerStub();
    if (Ov002_IsAtEndOfStoredCommandsStub() != 0) {
        goto shared;
    }
    for (;;) {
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
        if (Ov002_IsAtEndOfStoredCommandsStub() != 0) {
            break;
        }
    }
shared:
    Ov002_SeekMarkerStub();
    COMMAND_QUEUE.active = 0;
}
