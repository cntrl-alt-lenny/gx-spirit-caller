#include "../../game/ov004_profile.h"
#include "../ov004_setup_tables.h"

const UiAddressSetters gOv004_AddressEntrySetters = {
    {
        Ov004_SetIpAddress,
        Ov004_SetSubnetMask,
        Ov004_SetGateway,
        Ov004_SetPrimaryDns,
        Ov004_SetSecondaryDns,
    }
};
