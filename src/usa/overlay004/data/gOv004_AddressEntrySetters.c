#include "../ov004_setup_tables.h"

extern void Ov004_SetIpAddress(const u8 *digits);
extern void Ov004_SetSubnetMask(const u8 *digits);
extern void Ov004_SetGateway(const u8 *digits);
extern void Ov004_SetPrimaryDns(const u8 *digits);
extern void Ov004_SetSecondaryDns(const u8 *digits);

const UiAddressSetters gOv004_AddressEntrySetters = {
    {
        Ov004_SetIpAddress,
        Ov004_SetSubnetMask,
        Ov004_SetGateway,
        Ov004_SetPrimaryDns,
        Ov004_SetSecondaryDns,
    }
};
