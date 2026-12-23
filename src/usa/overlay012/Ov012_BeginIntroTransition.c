/* Ov012_BeginIntroTransition: choose the opening transition for the overlay and rebuild
 * its graphics. Clears the pending mode/param (data_02103fcc[0x3c]/[0x40]); if a
 * forced-intro is queued (func_ov000_021ac680) uses mode 5/param 2, else — unless
 * a load is still busy (func_02018b14) — derives the param from the saved slot's
 * number (Ov012State.selection): slot 3 → param 0, otherwise
 * func_ov000_021ae3a0. Always re-runs func_ov012_021cbdd4. Returns 1. */
#include "../game/ov012_state.h"

extern int func_ov000_021ac680(void *);
extern int func_02018b14(void);
extern int func_ov000_021ae3a0(void);
extern void func_ov012_021cbdd4(void);
extern char data_02103fcc[];

int Ov012_BeginIntroTransition(void) {
    Ov012State *state = &data_ov012_021cc5fc;
    *(int *)(data_02103fcc + 0x3c) = 0;
    *(int *)(data_02103fcc + 0x40) = 0;
    if (func_ov000_021ac680(data_ov012_021cc5fc.buttons) != 0) {
        *(int *)(data_02103fcc + 0x3c) = 5;
        *(int *)(data_02103fcc + 0x40) = 2;
    } else if (func_02018b14() == 0) {
        if (state->selection == 3)
            *(int *)(data_02103fcc + 0x40) = 0;
        else
            *(int *)(data_02103fcc + 0x40) = func_ov000_021ae3a0();
        *(int *)(data_02103fcc + 0x3c) = state->selection;
    }
    func_ov012_021cbdd4();
    return 1;
}
