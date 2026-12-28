#include "game/library_objects.h"

void PMi_PrependList(SndSleepCallback **head, SndSleepCallback *new_node) {
    if (head != 0) {
        new_node->next = *head;
        *head = new_node;
    }
}
