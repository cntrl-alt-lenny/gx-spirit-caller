#include "../game/system_calls.h"

int SysWork_HasMapMark(int place) {
    int marks = SAVED_SYSTEM()->mapMarks;

    return marks & (1 << (place - 1));
}
