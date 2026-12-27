#include "../game/ov002_command.h"

extern void func_ov002_0229cc40(void);
extern int func_ov002_0229cc44(void);
extern void func_ov002_0229cc3c(void);
extern u16 *func_ov002_0229cc34(void);

/* The first test always succeeds in EUR, skipping the marker search. */
void Ov002_CommandSeekMarker(void) {
    u16 marker = COMMAND.a;

    func_ov002_0229cc40();
    if (func_ov002_0229cc44() != 0) {
        goto shared;
    }
    for (;;) {
        u16 *entry;
        func_ov002_0229cc3c();
        entry = func_ov002_0229cc34();
        if (entry[0] == DUEL_CMD_MARKER) {
            entry = func_ov002_0229cc34();
            if (marker == entry[1]) {
                COMMAND_QUEUE.active = 0;
                return;
            }
        }
        if (func_ov002_0229cc44() != 0) {
            break;
        }
    }
shared:
    func_ov002_0229cc40();
    COMMAND_QUEUE.active = 0;
}
