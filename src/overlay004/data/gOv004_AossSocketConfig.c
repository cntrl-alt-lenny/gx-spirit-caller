/* What the AOSS client starts the sockets with. The two functions are Thumb code, and given as
 * addresses: the baseline names them. */
#include "game/dwc_session.h"

DwcApSocketSettings gOv004_AossSocketConfig = {
    0x01000000,
    (void *(*)(int, int))0x021dbf49,      /* Ov004_AllocAossSocketMemory */
    (void (*)(int, void *, int))0x021dbf31, /* Ov004_AossSocketFree */
    0,
    0, 0, 0, 0, 0,
    { 0x1000, 0x1000 },
};
