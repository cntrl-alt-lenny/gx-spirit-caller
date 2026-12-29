#include "../game/buddy_service.h"
#include "../game/dwc_status.h"

void GsMem_Free(void *block) {
    Dwc_FreeMemory(5, block, 0);
}
