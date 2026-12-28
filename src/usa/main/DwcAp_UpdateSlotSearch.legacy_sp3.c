#include <nitro/os_time.h>

typedef unsigned long long u64;
typedef struct { unsigned char state:4; unsigned char rest:4; char pad[3]; int value; char pad8[0x1c]; } Slot;
typedef struct {
 char pad0[0x300];
 Slot slots[1];
 char pad324[0x98c];
 u64 time;
 char padcb8[0x57];
 unsigned char index;
 unsigned char count;
 signed char selected;
 char padd12[3];
 unsigned char round;
} Game;
extern u64 _ll_udiv(u64, u64);
extern int DwcAp_AdvanceSearch(Game *, int state);
extern signed char DwcAp_GetNthSeenChannelIndex(int);
extern void DwcAp_StartSearch(const void *bssid, const void *ssid, int channel, int options);
extern char gWcmAnyBssid[];
int DwcAp_UpdateSlotSearch(Game *g) {
 if (_ll_udiv((OS_GetTick() - g->time) << 6, 0x82ea) >= 150 || g->slots[g->index].state == 1) {
  g->slots[g->index].state = 0;
  g->index++;
  if (g->count <= g->index) {
   g->round++;
   g->index = 0;
   g->selected = DwcAp_GetNthSeenChannelIndex(g->round);
  }
  if (g->selected < 0) {
   g->round = 0;
   return DwcAp_AdvanceSearch(g, 5);
  }
  g->time = OS_GetTick();
  DwcAp_StartSearch(gWcmAnyBssid, &g->slots[g->index].value, g->selected, 0x300000);
 }
 return 5;
}

