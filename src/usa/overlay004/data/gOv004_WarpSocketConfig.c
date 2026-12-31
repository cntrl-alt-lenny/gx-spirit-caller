#include "../../game/ov004_strings.h"
#include "../../game/dwc_session.h"

#include "../ov004_warp.h"

/* SOC_Startup uses the callbacks, wire-order addresses, MTU and receive buffer size.
 * The rest of the layout includes a string pointer, 4 and two zeros of unknown use. */
DwcApSocketSettings gOv004_WarpSocketConfig = {
    0x01000000, Ov004_WarpSocketAlloc, Ov004_WarpSocketFree, 0,
    0xb000a8c0, 0x00ffffff, 0xc800a8c0, 0x2000a8c0, 0,
    {0x1000, 0x1000}, 0, 0, {0},
    gOv004_WarpSocketText, 4, {0, 0},
};
