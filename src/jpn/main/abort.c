#include "../game/exit_callbacks.h"
#include "../game/runtime_state.h"

void abort(void) {
    Runtime_RaiseSignal(1);
    gExitState[0].isAborting = 1;
    exit(1);
}
