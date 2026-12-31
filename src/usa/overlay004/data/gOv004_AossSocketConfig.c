/* What the AOSS client starts the sockets with. The two functions are Thumb code. */
#include "../../game/dwc_session.h"

extern void *Ov004_AllocAossSocketMemory(int name, int size);
extern void Ov004_AossSocketFree(int name, void *p, int unusedSize);

DwcApSocketSettings gOv004_AossSocketConfig = {
    0x01000000,
    Ov004_AllocAossSocketMemory,
    Ov004_AossSocketFree,
    0,
    0, 0, 0, 0, 0,
    { 0x1000, 0x1000 },
};
