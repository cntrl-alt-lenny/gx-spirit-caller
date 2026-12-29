/* Use allocation kind 5 and pass the same size for both lengths. */

#include "../game/buddy_service.h"
#include "../game/dwc_status.h"

void *GsMem_ResizeBlock(void *p, int size) {
    return Dwc_ResizeBlock(5, p, size, size);
}
