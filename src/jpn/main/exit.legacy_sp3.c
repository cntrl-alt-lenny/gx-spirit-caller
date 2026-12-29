#include "../game/exit_callbacks.h"
#include "../game/runtime_state.h"

extern void __exit(int p);

void exit(int arg) {
    if (gExitState[0].isAborting == 0) {
        __destroy_global_chain();
        if (gExitState[0].beforeExit != 0) {
            gExitState[0].beforeExit();
            gExitState[0].beforeExit = 0;
        }
    }
    __exit(arg);
}
