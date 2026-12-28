#include "../../game/dwc_session.h"

extern void *Ov004_AllocTestMemory(int unused, int size);
extern void Ov004_FreeTestMemory(int unused, void *ptr, int size);

const DwcLinkSettings gOv004_ConnectionTestParams = {
    Ov004_AllocTestMemory, Ov004_FreeTestMemory, 3, 1, 0, 0
};
