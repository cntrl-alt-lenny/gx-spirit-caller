typedef unsigned short u16;
struct F02291248_F2 { u16 bit0:1; u16 pad:5; u16 tag6:6; u16 rest:4; };
struct F02291248_Self { u16 f0; struct F02291248_F2 f2; };
struct Card { unsigned id:13; unsigned rest:19; u16 pad; u16 state; u16 active; u16 pad2; int tail[2]; };
struct Player { int life; char pad[44]; struct Card cards[5]; char tail[2004]; };
struct State { int side; int target; int pad[5]; int slot; int targetslot; };
struct States { u16 state; char pad[18]; };
struct StatePlayer { struct States slots[107]; int pad[3]; };
struct IntPlayer { int n; char pad[2148]; };
extern struct State data_ov002_022cd3f4;
extern struct Player data_ov002_022cf16c[];
extern struct StatePlayer data_ov002_022cf1a2[];
extern struct IntPlayer data_ov002_022cf178[];
extern int func_0202b8f0(int unused0);
extern int func_0202ed90(int a0);
extern int func_ov002_021b9ecc(int a, int b);
/* The target supplies only r0 and r1 to this four-argument thunk. */
extern int func_ov002_021bbc58();
extern int func_ov002_021bc22c(unsigned side, unsigned id);
extern int func_ov002_021be384(int a0,int a1,int a2);
extern int func_ov002_021c325c(int self);
extern int func_ov002_021c8470(int a,int b);
extern int func_ov002_021c84a8(int a,int b);
extern int func_ov002_021c84c4(int a,int b);
extern int func_ov002_022575c8(int a0,int a1,int a2);
extern int func_ov002_0227d27c(int id);
extern int func_ov002_02291248(struct F02291248_Self *self, struct F02291248_Self *context);
static inline int positive(int value) { return value < 0 ? 0 : value; }
int func_ov002_02289dfc(struct F02291248_Self *self, struct F02291248_Self *context) {
 if (self->f2.tag6==20) {
 unsigned owner=self->f2.bit0;
 int side=data_ov002_022cd3f4.side;
 int slot=data_ov002_022cd3f4.slot;
 unsigned target=data_ov002_022cd3f4.target;
 int targetslot=data_ov002_022cd3f4.targetslot;
 int special=targetslot>=5;
 int i;
 int atk=0,def=0;
 switch(self->f0) {
 case 0x12cf: atk=400; def=atk; break;
 case 0x12d0: atk-=400; def=atk; break;
 case 0x12f1: atk=500; break;
 case 0x12f2: def=500; break;
 case 0x1329: atk=700; break;
 case 0x132a: def=700; break;
 case 0x1330: def-=500; break;
 case 0x13ee: atk-=700; break;
 case 0x1492: atk=func_ov002_021c325c(owner)*100; break;
 case 0x14eb: atk=-func_0202b8f0(data_ov002_022cf16c[target&1].cards[targetslot].id)/2; break;
 case 0x14be:
 atk=-data_ov002_022cf16c[owner&1].life;
 if(func_ov002_0227d27c(data_ov002_022cf16c[target&1].cards[targetslot].id)) return 0;
 if(data_ov002_022cf1a2[target&1].slots[targetslot].state) {
 if(atk<=-800) atk=-800;
 }
 break;
 case 0x15a6: if(!func_ov002_02291248(self,context)) return 0; atk=500; break;
 case 0x1882: atk=func_ov002_021bbc58(owner,11)*200; break;
 case 0x192d: atk=1500; break;
 case 0x16e3: def=data_ov002_022cf178[(1-owner)&1].n*200; atk=def; break;
 case 0x1763: def-=4000; break;
 case 0x1514: atk=500; break;
 case 0x153d: atk=200; def=500; break;
 case 0x1409:
 if(side!=target) {
 if(side==owner) {
 int count=0;
 if(!data_ov002_022cf1a2[side&1].slots[slot].state && func_ov002_022575c8((int)self,side,slot)) {
 for(i=0;i<=4;i++) {
 if(func_ov002_022575c8((int)self,owner,i) && !data_ov002_022cf16c[owner&1].cards[i].state)
 count+=1+(data_ov002_022cf16c[owner&1].cards[i].id==0x18fc);
 }
 if(func_ov002_021bc22c(1-owner,1)+1<count) return 1;
 }
 } else {
 if(!data_ov002_022cf1a2[target&1].slots[targetslot].state && func_ov002_022575c8((int)self,side,slot)) {
 int a=func_ov002_021c8470(target,targetslot);
 int b=func_ov002_021c8470(side,slot);
 if(a*2-b>=data_ov002_022cf16c[(1-owner)&1].life) return 1;
 }
 }
 }
 break;
 case 0x167b:
 for(i=0;i<=4;i++) {
 if(i!=targetslot && data_ov002_022cf16c[owner&1].cards[i].active) def+=func_ov002_021c84c4(owner,i);
 }
 break;
 case 0x1853:
 for(i=0;i<=4;i++) {
 if(func_ov002_022575c8((int)self,owner,i)) {
 int a=func_ov002_021c8470(owner,i);
 atk=a>atk?a:atk;
 }
 }
 break;
 case 0x1a60:
 if(owner==target) {
 if(func_0202ed90(func_ov002_021b9ecc(target,targetslot))) atk=800;
 }
 if(owner!=target) {
 if(func_0202ed90(func_ov002_021b9ecc(side,slot))) atk=800;
 }
 break;
 case 0x1a69: atk=500; break;
 }
 if(special) {
 int count=0;
 for(i=0;i<=4;i++) count+=func_ov002_021be384(side,i,1);
 if(count>1) {
 switch(self->f0) {
 case 0x12cf: return side==self->f2.bit0;
 case 0x12d0: return target==self->f2.bit0;
 }
 }
 if(owner==side && atk!=0) {
 int a=func_ov002_021c8470(side,slot);
 if(atk+a>=data_ov002_022cf16c[(1-owner)&1].life) return 1;
 }
 } else {
 if(side!=target && (atk|def)) {
 if(owner==target) {
 int state=data_ov002_022cf1a2[owner&1].slots[targetslot].state;
 int a=func_ov002_021c8470((1-owner),slot);
 int b;
 int change;
 if(state) b=func_ov002_021c84a8(owner,targetslot);
 else b=func_ov002_021c8470(owner,targetslot);
 if(state) {
 change=positive(-atk)+positive(def);
 } else {
 change=positive(-atk)+positive(atk);
 }
 int total=b+change;
 if(a<=total) {
 int damage=total-a;
 if(a>b) return 1;
 switch(func_ov002_021b9ecc(owner,targetslot)) {
 case 0x1292: return 1;
 }
 if(damage>=data_ov002_022cf16c[(1-owner)&1].life) return 1;
 }
 } else {
 int state=data_ov002_022cf1a2[(1-owner)&1].slots[targetslot].state;
 int a=func_ov002_021c8470(owner,slot);
 int b;
 int change;
 if(state) b=func_ov002_021c84a8((1-owner),targetslot);
 else b=func_ov002_021c8470((1-owner),targetslot);
 if(state) change=positive(atk)+positive(-def);
 else change=positive(atk)+positive(-atk);
 if(a<=b && a+change>b) return 1;
 if(!state) {
 int life=data_ov002_022cf16c[(1-owner)&1].life;
 if(a-b<life && a+change-b>=life) return 1;
 }
 }
 return 0;
 }
 }
 }
 return 0;
}
