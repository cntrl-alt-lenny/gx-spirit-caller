#include "../game/runtime_state.h"

struct Func020a6b30PoolStruct {
    char pad[12];
    int f12;
};
extern struct Func020a6b30PoolStruct gExitState;

void abort(void) {
    Runtime_RaiseSignal(1);
    gExitState.f12 = 1;
    exit(1);
}
