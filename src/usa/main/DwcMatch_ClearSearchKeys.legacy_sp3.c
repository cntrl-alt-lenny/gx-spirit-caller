#include <nitro/mi.h>

typedef struct {
    int _f0;
    void *handle; /* +0x4 */
    int _f8;
} Slot;

extern Slot gDwcMatchKeys[];
extern void Dwc_FreeMemory(int allocationKind, void *memory, int size);

void DwcMatch_ClearSearchKeys(void) {
    int i;
    Slot *slot = gDwcMatchKeys;
    for (i = 0; i < 0x9a; i++) {
        if (slot->handle != 0) {
            Dwc_FreeMemory(4, slot->handle, 0);
        }
        slot++;
    }
    Fill32(0, gDwcMatchKeys, 0x9a * sizeof(Slot));
}
