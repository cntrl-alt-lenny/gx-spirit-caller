#include "../game/buddy_service.h"

/* Takes the operation out of the list and frees it. */
void Gpi_RemoveOperation(GpConnection **connection, GpOperation *operation) {
    GpConnection *c = *connection;
    GpOperation *previous = 0;
    GpOperation *current;

    for (current = c->operations; current != 0; current = current->next) {
        if (current == operation) {
            if (previous == 0) {
                c->operations = current->next;
            } else {
                previous->next = operation->next;
            }
            Gpi_FreeOperation(connection, operation);
            return;
        }
        previous = current;
    }
}
