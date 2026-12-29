#ifndef GAME_OV004_PROFILE_H_
#define GAME_OV004_PROFILE_H_

#include "game/types.h"

/* Format network addresses and update the wireless profile. */

extern void Ov004_FormatGateway(char *dst);
extern void Ov004_FormatIpAddress(char *dst);
extern void Ov004_FormatPrimaryDns(char *dst);
extern void Ov004_FormatSecondaryDns(char *buffer);
extern void Ov004_FormatSubnetMask(char *dst);
extern void Ov004_SetGateway(const u8 *src);
extern void Ov004_SetIpAddress(const u8 *src);
extern void Ov004_SetNetworkName(const void *src);
extern void Ov004_SetPrimaryDns(const u8 *src);
extern void Ov004_SetSecondaryDns(const u8 *src);
extern void Ov004_SetSubnetMask(const u8 *src);
extern void Ov004_SetWepKey(const void *text);

#endif /* GAME_OV004_PROFILE_H_ */
