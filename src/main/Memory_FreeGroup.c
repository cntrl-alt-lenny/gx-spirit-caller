#include "game/memory.h"

/* Visit every block of the heap. */
extern void func_0207d320(void *head, void (*fn)(void *block, void *heap, int group), int group);

void Memory_FreeGroup(int group) {
    func_0207d320(data_02104f1c.heap, Memory_FreeIfGroup, group);
}
