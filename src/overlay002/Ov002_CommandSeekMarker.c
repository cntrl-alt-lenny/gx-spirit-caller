#include "game/ov002_command.h"

extern void func_ov002_0229cd50(void);
extern int func_ov002_0229cd54(void);
extern void func_ov002_0229cd4c(void);
extern u16 *func_ov002_0229cd44(void);

/* The first test always succeeds in EUR, skipping the marker search. */
void Ov002_CommandSeekMarker(void) {
    u16 marker = COMMAND.a;

    func_ov002_0229cd50();
    if (func_ov002_0229cd54() != 0) {
        goto shared;
    }
    for (;;) {
        u16 *entry;
        func_ov002_0229cd4c();
        entry = func_ov002_0229cd44();
        if (entry[0] == DUEL_CMD_MARKER) {
            entry = func_ov002_0229cd44();
            if (marker == entry[1]) {
                COMMAND_QUEUE.active = 0;
                return;
            }
        }
        if (func_ov002_0229cd54() != 0) {
            break;
        }
    }
shared:
    func_ov002_0229cd50();
    COMMAND_QUEUE.active = 0;
}
