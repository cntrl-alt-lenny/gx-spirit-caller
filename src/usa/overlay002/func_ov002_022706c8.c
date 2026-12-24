#include "../game/ov002_selection.h"

extern char data_ov002_022cf0c4[];
extern int Card_HasSameName(int a, int b);
extern int func_0202f110(int x);
extern int func_ov002_021b2f34(int arg0, int arg1, int arg2);
extern int Ov002_GetSlotCardId(int player, int idx);
extern int Ov002_CanTribute(int self, int player, int slot);
extern int Ov002_IsFieldSpell(int arg0);
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_GetSlotType(int player, int slot);
int func_ov002_022706c8(int player, int a, int b) {
 int sum = a + b;
 int id;
 if (sum > 4) return 0;
 if (Ov002_CanTribute(data_ov002_022cd220.player, player, sum) == 0) return 0;
 if (data_ov002_022cd220.player != player) {
  if (*(unsigned short *)(data_ov002_022cf0c4 + (player & 1) * 0x868 + sum * 20) == 0) return 0;
 }
 id = Ov002_GetSlotCardId(player, sum);
 switch (data_ov002_022cd220.card) {
 case 0x112e:
  if (Card_HasSameName(id, 0x112d) && func_ov002_021b2f34(player, sum, 0x1238)) return 0x800;
  break;
 case 0x128c:
  if (Card_HasSameName(id, 0xff8) && func_ov002_021b2f34(player, sum, 0x1238)) return 0x800;
  break;
 case 0x1758:
  if (Ov002_IsFieldSpell(0x175e) == 0) return 0;
  if (*(unsigned short *)(data_ov002_022cf0c4 + (player & 1) * 0x868 + sum * 20) && id == 0x173b) return 0x800;
  break;
 case 0x176c:
  if (Ov002_IsFieldSpell(0x169f) == 0) return 0;
  if (*(unsigned short *)(data_ov002_022cf0c4 + (player & 1) * 0x868 + sum * 20) && id == 0x173b) return 0x800;
  break;
 case 0x17c2:
  if (Card_HasSameName(id, 0x1122)) return 0x800;
  break;
 case 0x17c6:
  if (Ov002_GetSlotLevel(player, sum) >= 6 && Ov002_GetSlotType(player, sum) == 0x12) return 0x800;
  break;
 case 0x1894:
  if (Card_HasSameName(id, 0xff8)) return 0x800;
  break;
 case 0x18b9:
  if (Card_HasSameName(id, 0x18b8)) return 0x800;
  break;
 case 0x18e8:
  if (Card_HasSameName(id, 0x1707)) return 0x800;
  break;
 case 0x1982:
  if (Card_HasSameName(id, 0xfc9)) return 0x800;
  break;
 case 0x198c:
  if (Card_HasSameName(id, 0x17db)) return 0x800;
  break;
 case 0x19a5:
  if (Ov002_GetSlotType(player, sum) == 3) return 0x800;
  break;
 case 0x19f7:
  if (Card_HasSameName(id, 0x19f6)) return 0x800;
  break;
 case 0x19f8:
  if (Card_HasSameName(id, 0x19f7)) return 0x800;
  break;
 case 0x19f0:
  if (func_0202f110(id)) return 0x800;
  break;
 }
 return 0;
}

