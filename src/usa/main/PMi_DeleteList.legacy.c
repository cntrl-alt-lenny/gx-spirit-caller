#include "../game/power.h"
#include "../game/library_objects.h"

void PMi_DeleteList(PmCallback **head, PmCallback *node) {
    PmCallback *cur;
    PmCallback *prev;

    if (head == 0) {
        return;
    }
    cur = *head;
    prev = cur;
    while (cur != 0) {
        if (cur == node) {
            if (cur == prev) {
                *head = cur->next;
            } else {
                prev->next = cur->next;
            }
            return;
        }
        prev = cur;
        cur = cur->next;
    }
}
