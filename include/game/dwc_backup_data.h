#ifndef GAME_DWC_BACKUP_DATA_H_
#define GAME_DWC_BACKUP_DATA_H_

#include "game/types.h"

extern volatile unsigned short gDwcBackupFifoResult;    /* the last answer's code; 0 is success */
extern int gDwcBackupNvramDone;    /* 1 once an answer has arrived */
extern unsigned char gDwcBackupStatusBuffer[32];
extern u32 gDwcBackupWifiAddress;    /* base of the four Wi-Fi backup pages */

#endif /* GAME_DWC_BACKUP_DATA_H_ */
