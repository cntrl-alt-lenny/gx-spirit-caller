#include "../game/save.h"
#include "../game/system_calls.h"

SavedSystem *GetSystemWork(void) {
    return &gSave.system;
}
