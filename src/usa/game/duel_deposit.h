/* What Ov004_CloseWifiScene takes away before a Wi-Fi duel with a stranger. Ov004_OpenWifiScene and
 * Ov002_OpenDialog give it back. */
#ifndef GAME_DUEL_DEPOSIT_H_
#define GAME_DUEL_DEPOSIT_H_

#include "game/types.h"

extern struct { char pad00[0x68]; u16 wifiExperience, experience, points; } gSharedState_DepositBase;

#endif
