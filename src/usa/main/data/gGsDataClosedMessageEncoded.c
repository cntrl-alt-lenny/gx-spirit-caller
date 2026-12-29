#include "../../game/network_tables.h"

/* GsData_ClearRequests decodes the first 15 bytes with GsData_XorWithKey. */
const ClosedMessage gGsDataClosedMessageEncoded = {
    { 0x13, 0x1d, 1, 4, 0, 0, 0, 0x28, 0x1f, 6, 0x45, 0x34, 0x3f, 1, 0x1b, 0 },
};
