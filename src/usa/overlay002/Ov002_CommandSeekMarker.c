#include "../game/ov002_command.h"

extern void Ov002_SeekMarkerStub(void);
extern int func_ov002_0229cc44(void);
extern void func_ov002_0229cc3c(void);
extern Ov002Command *Ov002_GetStoredCommandStub(void);

/* The first test always succeeds in EUR, skipping the marker search. */
void Ov002_CommandSeekMarker(void) {
    u16 marker = COMMAND.a;

    Ov002_SeekMarkerStub();
    if (func_ov002_0229cc44() != 0) {
        goto shared;
    }
    for (;;) {
        Ov002Command *entry;
        func_ov002_0229cc3c();
        entry = Ov002_GetStoredCommandStub();
        if (entry->p == DUEL_CMD_MARKER) {
            entry = Ov002_GetStoredCommandStub();
            if (marker == entry->a) {
                COMMAND_QUEUE.active = 0;
                return;
            }
        }
        if (func_ov002_0229cc44() != 0) {
            break;
        }
    }
shared:
    Ov002_SeekMarkerStub();
    COMMAND_QUEUE.active = 0;
}
