#include "../game/system_work.h"

struct SavedSystem;

int Deck_LevelToStars(int level) {
    int rounded;

    (void) GetSystemWork();
    if (level == 0) {
        return 0;
    }
    rounded = level * 4 + 20;
    return (rounded / 40) + 1;
}
