#include <nitro/os_time.h>
#include <nitro/wcm.h>

#include "../game/dwc_session.h"
extern int DwcAp_GetConnectFlags(DwcApWork *p);
extern int DwcAp_SelectModeFlags(DwcApWork *p);
extern int WCM_ConnectAsync(struct WcmBssDesc *bssDesc, struct WepOptions *wep, unsigned int flags);
int DwcAp_TryConnect(DwcApWork *g) {
 int state = WCM_GetPhase();
 DwcApFound *r = &g->found[g->joinIndex];
 int flags;
 if (state == 3) {
  flags = DwcAp_SelectModeFlags(g);
  g->unkd14[1]++;
  if (g->unkd14[1] > 3) {
   g->unkd14[1] = 0; g->foundState[g->joinIndex].result = 1; return 9;
  }
  if (g->unkd14[1] != 1) {
   if (g->unkd14[0] == 1) g->unkd0b = 0;
   else if (g->unkd14[0] == 2) {
    g->unkd14[1] = 0; g->foundState[g->joinIndex].result = 3; return 9;
   } else if (g->unkd14[0] == 3) {
    g->unkd14[1] = 0; g->foundState[g->joinIndex].result = 4; return 9;
   } else if (g->unkd14[1] == 3) g->unkd0b = 0;
  }
  WCM_ConnectAsync(r, &g->wep,
                   flags | DwcAp_GetConnectFlags(g));
 } else if (state == 9) {
  g->unkd14[1] = 0; g->tick = OS_GetTick(); return 10;
 }
 return 8;
}
