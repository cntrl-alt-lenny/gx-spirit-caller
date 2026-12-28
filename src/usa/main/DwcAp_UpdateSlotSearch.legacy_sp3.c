#include <nitro/os_time.h>

typedef unsigned long long u64;
#include "../game/dwc_session.h"

extern u64 _ll_udiv(u64, u64);
extern int DwcAp_AdvanceSearch(DwcApWork *, int state);
extern signed char DwcAp_GetNthSeenChannelIndex(int);
extern void DwcAp_StartSearch(const void *bssid, const void *ssid, int channel, int options);
extern char gWcmAnyBssid[];
int DwcAp_UpdateSlotSearch(DwcApWork *g) {
 if (_ll_udiv((OS_GetTick() - g->tick) << 6, 0x82ea) >= 150 || g->candidates[g->candidate].searchState == 1) {
  g->candidates[g->candidate].searchState = 0;
  g->candidate++;
  if (g->candidateCount <= g->candidate) {
   g->unkd14[1]++;
   g->candidate = 0;
   g->channel = DwcAp_GetNthSeenChannelIndex(g->unkd14[1]);
  }
  if (g->channel < 0) {
   g->unkd14[1] = 0;
   return DwcAp_AdvanceSearch(g, 5);
  }
  g->tick = OS_GetTick();
  DwcAp_StartSearch(gWcmAnyBssid, g->candidates[g->candidate].ssid, g->channel, 0x300000);
 }
 return 5;
}

