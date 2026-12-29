#ifndef GAME_DWC_AP_BLOCKS_H_
#define GAME_DWC_AP_BLOCKS_H_

#include "../game/dwc_session.h"
#include "game/dwc_net_check_config.h"

extern DwcApWork *gDwcApSearch;
extern void *gDwcAp_WorkBlock2;                 /* block 2: the wireless manager's work memory */
extern DwcApSocketSettings *gDwcApSocketSettings;
extern DwcNetCheckConfig *gDwcApCallbacks;
extern DwcApContext *gDwcApContext;

#endif
