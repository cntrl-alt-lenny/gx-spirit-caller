#include "../game/duelist.h"

struct SavedSystem;

int Duelist_IsValid(int duelist) {
    (void) GetSystemWork();
    if (duelist < 100 && duelist > 0) {
        return 1;
    }
    return 0;
}
