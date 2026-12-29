#include "../game/buddy_service.h"
#include "../game/dwc_status.h"

void *GsMem_Alloc(int size) {
    return Dwc_AllocateMemory(0x5, size);
}
