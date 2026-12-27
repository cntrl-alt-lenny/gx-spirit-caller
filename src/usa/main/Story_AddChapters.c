#include "../game/system_calls.h"

void Story_AddChapters(int count) {
    SAVED_SYSTEM()->chapter += count;
}
