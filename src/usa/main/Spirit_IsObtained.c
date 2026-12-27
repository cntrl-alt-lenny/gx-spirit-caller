#include "../game/scene2d.h"

extern int Duelist_GetPerson(int duelist);

int Spirit_IsObtained(int duelist) {
    int index = Duelist_GetPerson(duelist) - 68;
    return (1 << index) & gSave.anySpirit;
}
