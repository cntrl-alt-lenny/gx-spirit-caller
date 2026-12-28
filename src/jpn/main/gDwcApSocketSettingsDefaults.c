#include "../game/dwc_session.h"

extern char data_020fe3f0[]; /* "NINTENDO-DS" */

/* What DwcAp_BuildSocketSettings starts from. It adds the memory functions and, for a saved
 * connection, the addresses. */
const DwcApSocketSettings gDwcApSocketSettingsDefaults = {
    0x01000000,
    0, 0,               /* alloc, free */
    1,                  /* isAutoAddress */
    0, 0, 0, 0, 0,      /* the addresses */
    { 0x1000, 0x1000 }, /* unk24 */
    data_020fe3f0,
    4,
};
