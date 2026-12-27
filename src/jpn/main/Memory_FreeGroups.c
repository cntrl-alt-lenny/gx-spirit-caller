#include "../game/memory.h"

/* Visit every block of the heap. */
extern void func_0207d238(void *head, void (*fn)(void *block, void *heap, int group), int group);

/* Free groups 0 to 2 when changing scenes. The file table is in group 4. */
void Memory_FreeGroups(void) {
    int group;

    for (group = 0; group < 3; group++) {
        func_0207d238(data_02104e3c.heap, Memory_FreeIfGroup, group);
    }
}
