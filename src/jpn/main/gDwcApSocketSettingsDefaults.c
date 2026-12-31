#include "../game/dwc_service_data.h"
#include "../game/dwc_session.h"

/* What DwcAp_BuildSocketSettings starts from. It adds the memory functions and, for a saved
 * connection, the addresses. */
const DwcApSocketSettings gDwcApSocketSettingsDefaults = {
    0x01000000,
    0, 0,               /* alloc, free */
    1,                  /* isAutoAddress */
    0, 0, 0, 0, 0,      /* the addresses */
    { 0x1000, 0x1000 },
    0, 0, { 0 },
    gDwcApSocketSettingsDefaultText,
    4,
};
