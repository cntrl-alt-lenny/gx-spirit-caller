#include "../game/library_objects.h"

void PMi_ExecuteList(PmCallback *n) {
    if (n == 0) {
        return;
    }
    do {
        n->func(n->arg);
        n = n->next;
    } while (n != 0);
}
