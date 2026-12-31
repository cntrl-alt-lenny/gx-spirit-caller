/* Gpi_FindOperation: search list (head=(*pp)->+0x424, link +0x20) for a
 * node whose +0x18 == key. On hit, if out!=0 store node, return 1.
 * On miss, if out!=0 store 0, return 0.
 */

#include "../game/buddy_service.h"

int Gpi_FindOperation(GpConnection **pp, GpOperation **out, int key) {
    GpOperation *n = (*pp)->operations;
    while (n != 0) {
        if (n->id == key) {
            if (out != 0) {
                *out = n;
            }
            return 1;
        }
        n = n->next;
    }
    if (out != 0) {
        *out = 0;
    }
    return 0;
}
