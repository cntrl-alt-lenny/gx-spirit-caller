#include "../game/ov002_selection.h"

struct Record { u32 card:13; u32 bit:1; u32 pad:8; u32 value:8; u32 pad2:2; u32 rest[4]; };
struct Player { char pad[0x30]; struct Record records[105]; char tail[4]; };
extern struct Player data_ov002_022cf08c[];
extern void func_ov002_0227a80c(void);
void func_ov002_0227aaac(int a, int b) {
 struct Record *r;
 data_ov002_022cd220.player = a;
 data_ov002_022cd220.slot = b;
 data_ov002_022cd220.active = 1;
 data_ov002_022cd220.mode = 0;
 r = &data_ov002_022cf08c[a & 1].records[b];
 data_ov002_022cd220.count = data_ov002_022cd220.distinct = 0;
 data_ov002_022cd220.index = r->value * 2 + r->bit;
 data_ov002_022cd220.card = r->card;
 data_ov002_022cd220.state = 2;
 data_ov002_022cd220.flags = 1;
 data_ov002_022cd220.savedCard = 0;
 func_ov002_0227a80c();
}

