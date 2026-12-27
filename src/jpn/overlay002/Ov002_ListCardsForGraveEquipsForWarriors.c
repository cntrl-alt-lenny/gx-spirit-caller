#include "game/ov002_areas.h"
#include "../game/ov002_duel.h"

struct Msg {
 u16 id;
 u16 owner:1; u16 slot:5; u16 r1:6; u16 mode:2; u16 r:2;
 u16 a:6; u16 b:9; u16 c:1;
 u16 pad;
 u32 more[4];
};

extern u32 Card_GetIcon(int id);
extern int Ov002_GetSlotType(int player, int slot);
extern int Ov002_MeetsEquipRules(void *self, int player, int idx);
extern void Ov002_AddToCardList(int player, int area, int sourceIndex);
void Ov002_ListCardsForGraveEquipsForWarriors(int player, int unused1, int unused2) {
 int flags[5];
 struct Msg m = {0};
 int i;
 int any = 0;
 int j;
 Ov002Player *pl;
 m.owner = player;
 m.slot = 11;
 m.mode = 0;
 pl = &data_ov002_022cf08c.players[player & 1];
 for (i = 0; i <= 4; i++) {
  if (pl->slots[i].card.id && pl->slots[i].active && Ov002_GetSlotType(player, i) == 0xf) {
   any = 1;
   flags[i] = 1;
  } else {
   flags[i] = 0;
  }
 }
 if (!any) return;
 i = 0;
 if (i < data_ov002_022cf08c.players[player & 1].graveCount) {
 do {
  Ov002CardWord *c = &pl->grave[i];
  int id = c->id;
  if (Card_GetIcon(id) == 3) {
   m.id = id;
   m.b = c->index * 2 + c->player;
   for (j = 0; j <= 4; j++) {
    if (flags[j] && Ov002_MeetsEquipRules(&m, player, j) == 1) {
     Ov002_AddToCardList(player, GRAVE, i);
     break;
    }
   }
  }
  i++;
 } while (i < data_ov002_022cf08c.players[player & 1].graveCount);
 }
}
