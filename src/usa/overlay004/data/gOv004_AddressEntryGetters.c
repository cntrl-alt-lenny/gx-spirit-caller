#include "../ov004_setup_tables.h"

extern void Ov004_FormatIpAddress(char *digits);
extern void Ov004_FormatSubnetMask(char *digits);
extern void Ov004_FormatGateway(char *digits);
extern void Ov004_FormatPrimaryDns(char *digits);
extern void Ov004_FormatSecondaryDns(char *digits);

const UiAddressGetters gOv004_AddressEntryGetters = {
    {
        Ov004_FormatIpAddress,
        Ov004_FormatSubnetMask,
        Ov004_FormatGateway,
        Ov004_FormatPrimaryDns,
        Ov004_FormatSecondaryDns,
    }
};
