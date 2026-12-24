#include "../game/ov002_duel.h"

extern char data_ov002_022cdb98[];
extern Ov002CardWord data_ov002_022cdba8[];
extern int Ov002_GetSlotCardId(int player, int index);
extern int Card_IsFusionSubstitute(int arg0);
extern int func_ov002_0227e804(int a);
extern int func_ov002_0227e65c(int unused0);
extern int func_ov002_0227e674(int target);
int func_ov002_0227e8c4(int player) {
 int owned[9], available[9];
 int special = 0;
 int i, id;
 unsigned j;
 Ov002CardWord *entry;
 for (j=0; j<9; j++) { available[j]=0; owned[j]=0; }
 for (i=0; i<=4; i++) {
  id=Ov002_GetSlotCardId(player,i);
  special |= Card_IsFusionSubstitute(id);
  owned[func_ov002_0227e804(id)]=1;
 }
 j=0;
 if (j < data_ov002_022cf08c.players[player & 1].handCount) {
  entry=data_ov002_022cf08c.players[player&1].hand;
  do {
   id=entry->id;
   special += Card_IsFusionSubstitute(id);
   owned[func_ov002_0227e804(id)]=1;
   j++;
   entry++;
  } while (j<data_ov002_022cf08c.players[player&1].handCount);
 }
 for(j=0; j<*(unsigned *)(data_ov002_022cdb98+0xc); j++) {
  if(func_ov002_0227e65c(j)==0) available[func_ov002_0227e804(data_ov002_022cdba8[j].id)]=1;
 }
 if(special && available[4]) return func_ov002_0227e674(0x18a9);
 if(special+owned[7] && available[6]) return func_ov002_0227e674(0x194d);
 if(special+owned[6] && available[7]) return func_ov002_0227e674(0x194e);
 if(special+owned[1]+owned[5]>=2 && available[4]) return func_ov002_0227e674(0x18a9);
 if(special+owned[4]+owned[5]>=2 && available[1]) return func_ov002_0227e674(0x18a6);
 if(special+owned[1]+owned[4]>=2 && available[5]) return func_ov002_0227e674(0x18f9);
 if(special+owned[2] && available[1]) return func_ov002_0227e674(0x18a6);
 if(special+owned[1] && available[2]) return func_ov002_0227e674(0x18a7);
 if(special+owned[3] && available[4]) return func_ov002_0227e674(0x18a9);
 if(special+owned[4] && available[3]) return func_ov002_0227e674(0x18a8);
 return -1;
}
