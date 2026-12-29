#include "../../game/ov004_profile.h"
#include "../ov004_setup_tables.h"

const UiAddressGetters gOv004_AddressEntryGetters = {
    {
        Ov004_FormatIpAddress,
        Ov004_FormatSubnetMask,
        Ov004_FormatGateway,
        Ov004_FormatPrimaryDns,
        Ov004_FormatSecondaryDns,
    }
};
