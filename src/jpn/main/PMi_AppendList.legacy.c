#include "../game/power.h"
#include "../game/library_objects.h"

void PMi_AppendList(PmCallback **head, PmCallback *new_node) {
    PmCallback *tail;
    PmCallback *next;

    if (head == 0) {
        return;
    }
    tail = *head;
    if (tail == 0) {
        new_node->next = 0;
        *head = new_node;
        return;
    }
    next = tail->next;
    while (next != 0) {
        tail = next;
        next = next->next;
    }
    new_node->next = next;
    tail->next = new_node;
}
