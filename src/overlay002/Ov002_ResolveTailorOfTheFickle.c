typedef unsigned short u16;
typedef unsigned char u8;
struct Slot { u16 side:1; u16 kind:4; u16 number:9; u16 state:2; };
struct Node { u16 prefix[2]; u16 low:2; u16 blocked:1; u16 high:13; struct {u16 lo:8; u16 hi:8;} count; struct Slot slots[5]; u16 start; };
extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern int Ov002_EffectStillFitsSlot(int effect, int player, int slot);
extern int Ov002_CanRetargetEquip(int player,int slot,int targetPlayer,int targetSlot);
extern int Ov002_GetEquippedSlot(int player,int slot);
extern void Ov002_ChangeEquipTarget(int arg0,int arg1);
int Ov002_ResolveTailorOfTheFickle(struct Node *self) {
 int b,a;
 int x,y,z,w;
 if(self->blocked) return 0;
 if(Ov002_IsTargetStillThere(self,0,&a) && Ov002_IsTargetStillThere(self,1,&b)) {
  x=(u8)a; y=(u8)((u16)a>>8); z=(u8)b; w=(u8)((u16)b>>8);
  if(!Ov002_EffectStillFitsSlot((int)self,x,y)) return 0;
  if(!Ov002_CanRetargetEquip(x,y,z,w)) return 0;
  if(Ov002_GetEquippedSlot(x,y)==b) return 0;
  if(Ov002_GetEquippedSlot(x,y)!=0xffff) Ov002_ChangeEquipTarget((u16)a,(u16)b);
 }
 return 0;
}

