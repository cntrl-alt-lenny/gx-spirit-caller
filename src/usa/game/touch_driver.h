#ifndef GAME_TOUCH_DRIVER_H_
#define GAME_TOUCH_DRIVER_H_

#include "../game/touch_panel.h"

extern TpWork gTpWork;
extern TpCalibration gTpCalibration;    /* at 0x18 in gTpWork, under its own address */
extern unsigned short gTpInitialized;

#endif /* GAME_TOUCH_DRIVER_H_ */
